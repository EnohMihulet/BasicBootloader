#include "../../../include/bootInfo.h"

static CHAR16 newline[]	= u"\r\n";

// Define GUID instances
static EFI_GUID g_EfiGraphicsOutputProtocolGuid = EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID;
static EFI_GUID g_EfiSimpleFileSystemProtocolGuid = EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;
static EFI_GUID g_EfiLoadedImageProtocolGuid = EFI_LOADED_IMAGE_PROTOCOL_GUID;
static EFI_GUID g_EfiFileInfoGuid = EFI_FILE_INFO_GUID;
static EFI_GUID g_EfiFileSystemInfoGuid = EFI_FILE_SYSTEM_INFO_GUID;
static EFI_GUID g_EfiACPI20TableGuid = EFI_ACPI_20_TABLE_GUID;
static EFI_GUID g_ACPITableGuid = ACPI_TABLE_GUID;

typedef VOID (*KernelEntry)(BootInfo*);


static void print(SIMPLE_TEXT_OUTPUT_INTERFACE* con, const CHAR16* str) {
	con->OutputString(con, str);
}

static CHAR16* utoa10(UINTN val, CHAR16* end) {
	if (val == 0) {
		*(--end) = u'0'; 
		return end;
	}

	while (val) {
		*(--end) = (CHAR16)(u'0' + (val % 10));
		val /= 10;
	}
	return end;
}

static CHAR16* utohex(UINT64 val, CHAR16* end) {
	const CHAR16* digits = u"0123456789ABCDEF";

	if (val == 0) {
		*(--end) = u'0';
		return end;
	}

	while (val) {
		*(--end) = digits[val & 0xFULL];
		val >>= 4;
	}
	return end;
}

static void printErr(SIMPLE_TEXT_OUTPUT_INTERFACE* errCon, CHAR16* msg, EFI_STATUS status) 
{
	errCon->OutputString(errCon, msg);

	switch (status) {
		case EFI_SUCCESS:
			errCon->OutputString(errCon, u"EFI_SUCCESS\r\n"); break;
		case EFI_INVALID_PARAMETER:
			errCon->OutputString(errCon, u"EFI_INVALID_PARAMETER\r\n"); break;
		case EFI_UNSUPPORTED:
			errCon->OutputString(errCon, u"EFI_UNSUPPORTED\r\n"); break;
		case EFI_BUFFER_TOO_SMALL:
			errCon->OutputString(errCon, u"EFI_BUFFER_TOO_SMALL\r\n"); break;
		case EFI_DEVICE_ERROR:
			errCon->OutputString(errCon, u"EFI_DEVICE_ERROR\r\n"); break;
		case EFI_WRITE_PROTECTED:
			errCon->OutputString(errCon, u"EFI_WRITE_PROTECTED\r\n"); break;
		case EFI_OUT_OF_RESOURCES:
			errCon->OutputString(errCon, u"EFI_OUT_OF_RESOURCES\r\n"); break;
		case EFI_VOLUME_CORRUPTED:
			errCon->OutputString(errCon, u"EFI_VOLUME_CORRUPTED\r\n"); break;
		case EFI_VOLUME_FULL:
			errCon->OutputString(errCon, u"EFI_VOLUME_FULL\r\n"); break;
		case EFI_NO_MEDIA:
			errCon->OutputString(errCon, u"EFI_NO_MEDIA\r\n"); break;
		case EFI_MEDIA_CHANGED:
			errCon->OutputString(errCon, u"EFI_MEDIA_CHANGED\r\n"); break;
		case EFI_NOT_FOUND:
			errCon->OutputString(errCon, u"EFI_NOT_FOUND\r\n"); break;
		case EFI_ACCESS_DENIED:
			errCon->OutputString(errCon, u"EFI_ACCESS_DENIED\r\n"); break;
		case EFI_ALREADY_STARTED:
			errCon->OutputString(errCon, u"EFI_ALREADY_STARTED\r\n"); break;
		default:
			errCon->OutputString(errCon, u"EFI_ERROR_UNKNOWN\r\n"); break;
	}
}

int setGraphicOutputMode(SIMPLE_TEXT_OUTPUT_INTERFACE* err, EFI_GRAPHICS_OUTPUT_PROTOCOL* gop) {

	UINT32 maxWidth = gop->Mode->Info->HorizontalResolution;
	UINT32 maxHeight = gop->Mode->Info->VerticalResolution;

	for (UINT32 i = 0; i < gop->Mode->MaxMode; i++) {
		EFI_GRAPHICS_OUTPUT_MODE_INFORMATION* info;
		UINTN infoSize;

		EFI_STATUS status = gop->QueryMode(gop, i, &infoSize, &info);
		if (status != EFI_SUCCESS) {
			printErr(err, u"QueryMode: ", status);
			continue;
		}

		if (info->PixelFormat == PixelRedGreenBlueReserved8BitPerColor ||
			info->PixelFormat == PixelBlueGreenRedReserved8BitPerColor) {

			CHAR16 msgBuffer[128];
			CHAR16* p = msgBuffer + (sizeof(msgBuffer) / sizeof(msgBuffer[0]));
			*--p = 0;
		
			p = utoa10(info->HorizontalResolution, p);
			p -= 3; p[0] = u' '; p[1] = u'x'; p[2] = u' ';
			p = utoa10(info->VerticalResolution, p);
			print(err, newline);

			if (info->HorizontalResolution < maxWidth || info->VerticalResolution < maxHeight) continue;

			maxWidth = info->HorizontalResolution;
			maxHeight = info->VerticalResolution;

			EFI_STATUS status2 = gop->SetMode(gop, i); 
			if (status2 != EFI_SUCCESS) {
				printErr(err, u"SetMode: ", status2);
				continue;
			}
			print(err, u"SetMode: Success\r\n");
		}
	}
	return 0;
}

static void printGraphicsInfo(SIMPLE_TEXT_OUTPUT_INTERFACE* con, EFI_GRAPHICS_OUTPUT_PROTOCOL* gop) {
	UINT32 w = gop->Mode->Info->HorizontalResolution;
	UINT32 h = gop->Mode->Info->VerticalResolution;
	UINT32 psl = gop->Mode->Info->PixelsPerScanLine;
	UINT64 fb = gop->Mode->FrameBufferBase;

	CHAR16 msgBuffer[128];
	CHAR16* p = msgBuffer + (sizeof(msgBuffer) / sizeof(msgBuffer[0]));
	*--p = 0;

	print(con, u"PixelFormat: ");
	switch (gop->Mode->Info->PixelFormat) {
		case PixelRedGreenBlueReserved8BitPerColor: print(con, u"RGBR "); break;
		case PixelBlueGreenRedReserved8BitPerColor: print(con, u"BGRR "); break;
		case PixelBltOnly: print(con, u"BltOnly "); break;
		case PixelBitMask: print(con, u"BitMask "); break;
		default: print(con, u"PIXEL FORMAT NOT RECOGNIZED");
	}


	p = utohex(fb, p);
	p -= 2; p[0] = u'0'; p[1] = u'x';
	p -= 4; p[0] = u' '; p[1] = u'f'; p[2] = u'b'; p[3] = u'=';

	p = utoa10(psl, p);
	p -= 7; p[0] = u's'; p[1] = u't'; p[2] = u'r'; p[3] = u'i'; p[4] = u'd'; p[5] = u'e'; p[6] = u'=';
	p -= 1; p[0] = u' ';

	p = utoa10(h, p);
	p -= 3; p[0] = u' '; p[1] = u'x'; p[2] = u' ';

	p = utoa10(w, p);
	p -= 5; p[0] = u'G'; p[1] = u'O'; p[2] = u'P'; p[3] = u':'; p[4] = u' ';

	print(con, p);
	print(con, newline);
}

static int parseElfExeHeader(CHAR8* buf, Elf64_Ehdr* info) {

	memcpy(info, buf, sizeof(Elf64_Ehdr));

	if (info->e_indent[0] != 0x7f || info->e_indent[1] != 'E' || info->e_indent[2] != 'L' || info->e_indent[3] != 'F') return -1;
	if (info->e_indent[4] != 0x02 || info->e_indent[5] != 0x01) return -1;

	if (info->e_type != ET_EXEC && info->e_type != ET_DYN) return -1;
	if (info->e_machine != EM_AARCH64) return -1;
	if (info->e_phentsize != sizeof(Elf64_Phdr)) return -1;
	if (info->e_phnum <= 0) return -1;

	return 0;
}

static int parseProgramHeaderTable(CHAR8* buf, Elf64_Ehdr* elfHdrInfo, Elf64_Phdr* hdrTable) {
	buf += elfHdrInfo->e_phoff;

	for (int i = 0; i < elfHdrInfo->e_phnum; i++) {
		Elf64_Phdr* programHdr = &(hdrTable[i]);

		memcpy(programHdr, buf, sizeof(Elf64_Phdr));
		buf += elfHdrInfo->e_phentsize;

		if (programHdr->p_filesz > programHdr->p_memsz) {
			buf -= elfHdrInfo->e_phoff - ((i + 1) * elfHdrInfo->e_phentsize);
			return -1;
		}

		// Alignment is not 0 and a power of 2
		if (programHdr->p_align != 0 && __builtin_popcountll(programHdr->p_align) != 1) {
			buf -= elfHdrInfo->e_phoff - ((i + 1) * elfHdrInfo->e_phentsize);
			return -1;
		}
	}

	buf -= elfHdrInfo->e_phoff - (elfHdrInfo->e_phnum * elfHdrInfo->e_phentsize);
	return 0;
}

static UINTN getSegmentCount(Elf64_Ehdr* elfHeaderInfo, Elf64_Phdr* programHeaderTable) {
	UINTN loadCount = 0;
	for (UINT16 i = 0; i < elfHeaderInfo->e_phnum; i++) {
		Elf64_Phdr* programHdr = &(programHeaderTable[i]);
		if (programHdr->p_type == PT_LOAD) loadCount++;
	}
	return loadCount;
}

static UINT16 setUpLoadSegments(PT_LOAD_Segment* ptLoadSegments, Elf64_Ehdr* elfHeaderInfo, Elf64_Phdr* programHeaderTable, EFI_SYSTEM_TABLE* SystemTable, SIMPLE_TEXT_OUTPUT_INTERFACE* err) {
	PT_LOAD_Segment* ptLoadSegment = &(ptLoadSegments[0]);
	for (UINT16 i = 0; i < elfHeaderInfo->e_phnum; i++) {
		Elf64_Phdr* programHdr = &(programHeaderTable[i]);
		if (programHdr->p_type != PT_LOAD) continue;

		ptLoadSegment->segmentStart = (programHdr->p_vaddr & ~0xFFF); // Align down 
		ptLoadSegment->segmentEnd = ((programHdr->p_vaddr + programHdr->p_memsz + 0xFFF) & ~0xFFF); // Align up 
		ptLoadSegment->numPages = (ptLoadSegment->segmentEnd - ptLoadSegment->segmentStart) / 0x1000;
		
		if (programHdr->p_flags & PF_X) ptLoadSegment->memoryType = EfiLoaderCode;
		else ptLoadSegment->memoryType = EfiLoaderData;

		ptLoadSegment->flags = programHdr->p_flags;
		ptLoadSegment->fileSize = programHdr->p_filesz;
		ptLoadSegment->memSize = programHdr->p_memsz;
		ptLoadSegment->vAddr = programHdr->p_vaddr;

		EFI_STATUS status = SystemTable->BootServices->AllocatePages(AllocateAnyPages, ptLoadSegment->memoryType, ptLoadSegment->numPages, &ptLoadSegment->pAddr);
		printErr(err, u"AllocatePages - PT_LOAD segment: ", status);
		if (status != EFI_SUCCESS) return -1;

		ptLoadSegment->dst = ptLoadSegment->pAddr + (programHdr->p_vaddr - ptLoadSegment->segmentStart);

		ptLoadSegment++;
	}
	return 0;
}

static UINT16 fillPages(PT_LOAD_Segment* ptLoadSegments, VOID* fileBuf, Elf64_Ehdr* elfHeaderInfo, Elf64_Phdr* programHeaderTable) {
	PT_LOAD_Segment* ptLoadSegment = &(ptLoadSegments[0]);
	for (UINT16 i = 0; i < elfHeaderInfo->e_phnum; i++) {
		Elf64_Phdr* programHdr = &(programHeaderTable[i]);
		CHAR8* tempFileBuf = (CHAR8*)fileBuf + programHdr->p_offset;

		if (programHdr->p_type != PT_LOAD) continue;

		memcpy((VOID*)ptLoadSegment->dst, tempFileBuf, programHdr->p_filesz);

		UINTN BSS_Size = programHdr->p_memsz - programHdr->p_filesz;
		memset((VOID*)ptLoadSegment->dst + programHdr->p_filesz, 0, BSS_Size); // Zero the BSS 

		ptLoadSegment++;
	}
	return 0;
}

static UINT16 startBuildBootInfo(BootInfo* bootInfo, EFI_GRAPHICS_OUTPUT_PROTOCOL* gop, EFI_SYSTEM_TABLE* SystemTable, PT_LOAD_Segment* ptLoadSegments, UINTN segmentLoadCount, SIMPLE_TEXT_OUTPUT_INTERFACE* err) {
	bootInfo->GraphicsInfo.BasePAddr = gop->Mode->FrameBufferBase;
	bootInfo->GraphicsInfo.Format = gop->Mode->Info->PixelFormat;
	bootInfo->GraphicsInfo.Width = gop->Mode->Info->HorizontalResolution;
	bootInfo->GraphicsInfo.Height = gop->Mode->Info->VerticalResolution;
	bootInfo->GraphicsInfo.Pitch = gop->Mode->Info->PixelsPerScanLine;

	UINTN entryCount = SystemTable->NumberOfTableEntries;
	for (UINTN i = 0; i < entryCount; i++) {
		EFI_CONFIGURATION_TABLE cTable = SystemTable->ConfigurationTable[i];

		if (guidcmp(cTable.VendorGuid, g_EfiACPI20TableGuid) != 0 || guidcmp(cTable.VendorGuid, g_ACPITableGuid) != 0) continue;

		RSDP* rsdp = cTable.VendorTable;
		if (strncmp((CHAR8*)rsdp->Signature, (CHAR8*)"RSD PTR ", 8) != 0) continue;

		if (rsdp->Revision >= 2 && !doExtendedRSDPChecksum(rsdp)) continue;
		if (!doRSDPChecksum(rsdp)) continue;

		UINTN len = (rsdp->Revision >= 2) ? rsdp->Length : 20;
		memcpy(&bootInfo->rdsp, rsdp, len);

		break;
	}

	bootInfo->Version = 1;
	bootInfo->Size = sizeof(BootInfo);
	bootInfo->SegmentCount = segmentLoadCount;
	if (segmentLoadCount > 16) print(err, u"SegmentCount is greater than size of segments in BootInfo");

	for (UINT16 i = 0; i < 16; i++) {
		bootInfo->Segments[i].PAddr = ptLoadSegments[i].pAddr;
		bootInfo->Segments[i].VAddr = ptLoadSegments[i].vAddr;
		bootInfo->Segments[i].FilesSize = ptLoadSegments[i].fileSize;
		bootInfo->Segments[i].MemSize = ptLoadSegments[i].memSize;
		bootInfo->Segments[i].Flags = ptLoadSegments[i].flags;
	}

	return 0;
}


EFI_STATUS EfiMain(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE* SystemTable) {
	SIMPLE_TEXT_OUTPUT_INTERFACE* con = SystemTable->ConOut;
	SIMPLE_TEXT_OUTPUT_INTERFACE* err = SystemTable->StdErr;
	EFI_STATUS status;
	int errorVal;

	EFI_GRAPHICS_OUTPUT_PROTOCOL* gop = 0;
	status = SystemTable->BootServices->LocateProtocol(&g_EfiGraphicsOutputProtocolGuid, 0, (VOID**)&gop);
	printErr(err, u"LocateProtocol - GraphicsOutputProtocol: ", status);

	// setGraphicOutputMode(err, gop);
	printGraphicsInfo(con, gop);

	// Use image handle to get the loaded image protocol
	EFI_LOADED_IMAGE_PROTOCOL* lip = 0;
	status = SystemTable->BootServices->OpenProtocol(ImageHandle, &g_EfiLoadedImageProtocolGuid, (VOID**)&lip, ImageHandle, 0, EFI_OPEN_PROTOCOL_BY_HANDLE_PROTOCOL);
	printErr(err, u"OpenProtocol - LoadedImageProtocol: ", status);

	// Using the device handle, open the simple file system protocol
	EFI_HANDLE deviceHandle = lip->DeviceHandle;
	EFI_SIMPLE_FILE_SYSTEM_PROTOCOL* sfsp = 0;
	status = SystemTable->BootServices->OpenProtocol(deviceHandle, &g_EfiSimpleFileSystemProtocolGuid, (VOID**)&sfsp, ImageHandle, 0, EFI_OPEN_PROTOCOL_BY_HANDLE_PROTOCOL);
	printErr(err, u"OpenProtocol - SimpleFileSystemProtocol: ", status);

	// Get the root directory from the simple filesystem protocol
	EFI_FILE_PROTOCOL* fp = 0;
	status = sfsp->OpenVolume(sfsp, &fp);
	printErr(err, u"OpenVolume: ", status);

	// Open kernel.elf starting from the root directory
	EFI_FILE_PROTOCOL* open_fp = 0;
	status = fp->Open(fp, &open_fp, u"\\EFI\\BOOT\\kernel.elf", EFI_FILE_MODE_READ, EFI_FILE_READ_ONLY);
	printErr(err, u"Open - EFI\\BOOT\\kernel.elf: ", status);

	status = fp->Close(fp);
	printErr(err, u"Close - root directory: ", status);

	// Get info about kernel.elf 
	UINTN fileInfoSize = 0;
	EFI_FILE_INFO* fileInfoBuf = 0;
	status = open_fp->GetInfo(open_fp, &g_EfiFileInfoGuid, &fileInfoSize, (VOID*)fileInfoBuf);
	printErr(err, u"GetInfo - EFI\\BOOT\\kernel.elf: ", status);

	// Allocate enough memory for kernel.elf info
	status = SystemTable->BootServices->AllocatePool(EfiLoaderData, fileInfoSize, (VOID**)&fileInfoBuf);
	printErr(err, u"AllocatePool - kernel.elf info: ", status);

	// Get info again, but with correctly sized buffer
	status = open_fp->GetInfo(open_fp, &g_EfiFileInfoGuid, &fileInfoSize, (VOID*)fileInfoBuf);
	printErr(err, u"GetInfo - EFI\\BOOT\\kernel.elf: ", status);

	// Allocate enough memory for kernel.elf
	VOID* fileBuf = 0;
	status = SystemTable->BootServices->AllocatePool(EfiLoaderData, fileInfoBuf->FileSize, &fileBuf);
	printErr(err, u"AllocatePool - kernel.elf file buffer: ", status);
	
	// Read kernel.elf into memory
	UINTN toRead = fileInfoBuf->FileSize;
 	status = open_fp->Read(open_fp, &toRead, fileBuf);
	printErr(err, u"Read - EFI\\BOOT\\kernel.elf: ", status);

	if (toRead != fileInfoBuf->FileSize) {
		print(err, u"toRead != fileInfoBuf->FileSize"); 
		return -1;
	}

	// Close kernel.elf 
	status = open_fp->Close(open_fp);
	printErr(err, u"Close - EFI\\BOOT\\kernel.elf: ", status);

	// Free fileInfoBuf
	status = SystemTable->BootServices->FreePool(fileInfoBuf);
	printErr(err, u"FreePool - kernel.elf info: ", status);
	
	// Parse kernel.elf executable header
	Elf64_Ehdr elfHeaderInfo;
	errorVal = parseElfExeHeader((CHAR8*)fileBuf, &elfHeaderInfo);
	if (errorVal != 0) print(err, u"parseElfExeHeader: Failure\r\n");
	else print(err, u"parseElfExeHeader: Success\r\n");

	// Allocate memory for the kernel.elf program header table
	UINTN programHeaderTableSize = sizeof(Elf64_Phdr) * elfHeaderInfo.e_phnum;
	Elf64_Phdr* programHeaderTable = 0;
	status = SystemTable->BootServices->AllocatePool(EfiLoaderData, programHeaderTableSize, (VOID**)&programHeaderTable);
	printErr(err, u"AllocatePool - program header table: ", status);

	// Parse kernel.elf program header table
	errorVal = parseProgramHeaderTable((CHAR8*)fileBuf, &elfHeaderInfo, programHeaderTable);
	if (errorVal != 0) print(err, u"parseProgramHeaderTable: Failure\r\n");
	else print(err, u"parseProgramHeaderTable: Success\r\n");

	// Get number of PT_LOAD segments
	UINTN loadCount = getSegmentCount(&elfHeaderInfo, programHeaderTable);
	
	// Allocate PT_LOAD segments
	PT_LOAD_Segment* ptLoadSegments = 0;
	status = SystemTable->BootServices->AllocatePool(EfiLoaderData, loadCount * sizeof(PT_LOAD_Segment), (VOID**)&ptLoadSegments);
	printErr(err, u"AllocatePool - PT_LOAD segments: ", status);

	// Compute page bounds, set memory type of PT_LOAD segments, and allocate pages
	errorVal = setUpLoadSegments(ptLoadSegments, &elfHeaderInfo, programHeaderTable, SystemTable, err);
	if (errorVal != 0) print(err, u"setUpLoadSegments: Failure\r\n");
	else print(err, u"setUpLoadSegments: Success\r\n");

	// Fill the pages with segment's data
	errorVal = fillPages(ptLoadSegments, fileBuf, &elfHeaderInfo, programHeaderTable);
	if (errorVal != 0) print(err, u"fillPages: Failure\r\n");
	else print(err, u"fillPages: Success\r\n");

	VOID* entry;
	UINT8 entryFound = 1;
	for (UINT16 i = 0; i < loadCount; i++) {

		PT_LOAD_Segment* segment = &ptLoadSegments[i];
		UINTN segmentStart = (segment->vAddr & ~0xFFF); // Align down 
		UINTN segmentEnd = ((segment->vAddr + segment->memSize + 0xFFF) & ~0xFFF); // Align up 
		
		if (segment->flags & PF_X) flushICacheRange((VOID*)segment->dst, (VOID*)segment->dst + segment->memSize);

		if (segmentStart <= elfHeaderInfo.e_entry && elfHeaderInfo.e_entry < segmentEnd) {
			entry = (VOID*)(segment->pAddr + (elfHeaderInfo.e_entry - segmentStart));
			entryFound = 0;
		}
	}
	
	if (entryFound == 1) {
		print(err, u"Failed to locate kernel entry");
		return -1;
	}
	else print(err, u"entry to kernel found");

	// Build BootInfo
	BootInfo* bootInfo;

	status = SystemTable->BootServices->AllocatePool(EfiLoaderData, sizeof(BootInfo), (VOID**)&bootInfo);
	printErr(err, u"AllocatePool: ", status);

	startBuildBootInfo(bootInfo, gop, SystemTable, ptLoadSegments, loadCount, err);

	// Free buffer holding the pt load segments
	status = SystemTable->BootServices->FreePool(ptLoadSegments);
	printErr(err, u"FreePool - ptLoadSegments: ", status);

	// Free buffer holding programHeaderTable
	status = SystemTable->BootServices->FreePool(programHeaderTable);
	printErr(err, u"FreePool - programHeaderTable: ", status);

	// Free buffer holding kernel.elf
	status = SystemTable->BootServices->FreePool(fileBuf);
	printErr(err, u"FreePool - fileBuf: ", status);

	// Get memory map
	UINTN memoryMapSize = 0;
	EFI_MEMORY_DESCRIPTOR* memoryDescriptor = 0;
	UINTN mapKey;
	UINTN descriptorSize = 0;
	UINT32 descriptorVersion;
	status = SystemTable->BootServices->GetMemoryMap(&memoryMapSize, memoryDescriptor, &mapKey, &descriptorSize, &descriptorVersion);
	printErr(err, u"GetMemoryMap: ", status);

	if (descriptorSize == 0) descriptorSize = 2*sizeof(EFI_MEMORY_DESCRIPTOR);

	status = SystemTable->BootServices->AllocatePool(EfiLoaderData, memoryMapSize + 2*descriptorSize, (VOID**)&memoryDescriptor); 
	printErr(err, u"AllocatePool - memory map: ", status);

	print(err, u"ExitBootServices\r\n");
	while (1) {
		status = SystemTable->BootServices->GetMemoryMap(&memoryMapSize, memoryDescriptor, &mapKey, &descriptorSize, &descriptorVersion);

		// Update bootInfo
		bootInfo->MMapInfo.Size = memoryMapSize;
		bootInfo->MMapInfo.DescSize = descriptorSize;
		bootInfo->MMapInfo.DescVersion = descriptorVersion;
		bootInfo->MMapInfo.MMap = memoryDescriptor;

		status = SystemTable->BootServices->ExitBootServices(ImageHandle, mapKey);
		if (status == EFI_SUCCESS) break;
	}

	((KernelEntry)entry)(bootInfo);

	return EFI_SUCCESS;
}
