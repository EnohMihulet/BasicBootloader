typedef unsigned long long UINTN;
typedef unsigned long long UINTPTR;
typedef unsigned short	   CHAR16;
typedef unsigned char	   CHAR8;
typedef void		   VOID;
typedef unsigned long long UINT64;
typedef unsigned int	   UINT32;
typedef unsigned short	   UINT16;
typedef signed short	   INT16;
typedef unsigned char	   UINT8;
typedef char		   BOOL;

typedef void*	 	   EFI_HANDLE;
typedef unsigned long long EFI_STATUS;
typedef unsigned long long EFI_PHYSICAL_ADDRESS;
typedef unsigned long long EFI_VIRTUAL_ADDRESS;

#define EFI_SUCCESS 		((EFI_STATUS)0x0000000000000000ULL)
#define EFI_INVALID_PARAMETER   ((EFI_STATUS)0x8000000000000002ULL)
#define EFI_UNSUPPORTED		((EFI_STATUS)0x8000000000000003ULL)
#define EFI_BUFFER_TOO_SMALL	((EFI_STATUS)0x8000000000000005ULL)
#define EFI_DEVICE_ERROR	((EFI_STATUS)0x8000000000000007ULL)
#define EFI_WRITE_PROTECTED 	((EFI_STATUS)0x8000000000000008ULL)
#define EFI_OUT_OF_RESOURCES	((EFI_STATUS)0x8000000000000009ULL)
#define EFI_VOLUME_CORRUPTED	((EFI_STATUS)0x800000000000000AULL)
#define EFI_VOLUME_FULL	 	((EFI_STATUS)0x800000000000000BULL)
#define EFI_NO_MEDIA		((EFI_STATUS)0x800000000000000CULL)
#define EFI_MEDIA_CHANGED	((EFI_STATUS)0x800000000000000DULL)
#define EFI_NOT_FOUND 		((EFI_STATUS)0x800000000000000EULL)
#define EFI_ACCESS_DENIED  	((EFI_STATUS)0x800000000000000FULL)
#define EFI_ALREADY_STARTED	((EFI_STATUS)0x8000000000000014ULL)

#define EFI_OPEN_PROTOCOL_BY_HANDLE_PROTOCOL   0x00000001

#define EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID	{0x9042A9DE, 0x23DC, 0x4A38, {0x96,0xFB,0x7A,0xDE,0xD0,0x80,0x51,0x6A}}
#define EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID    {0x964E5B22, 0x6459, 0x11D2, {0x8E,0x39,0x00,0xA0,0xC9,0x69,0x72,0x3B}}
#define EFI_LOADED_IMAGE_PROTOCOL_GUID	   	{0x5B1B31A1, 0x9562, 0x11D2, {0x8E,0x3F,0x00,0xA0,0xC9,0x69,0x72,0x3B}}
#define EFI_FILE_INFO_GUID 			{0x09576E92, 0x6D3F, 0x11D2, {0x8E,0x39,0x00,0xA0,0xC9,0x69,0x72,0x3B}}
#define EFI_FILE_SYSTEM_INFO_GUID 		{0x09576E93, 0x6D3F, 0x11D2, {0x8E,0x39,0x00,0xA0,0xC9,0x69,0x72,0x3B}}
#define EFI_ACPI_20_TABLE_GUID 			{0x8868E871, 0xE4F1, 0x11D3, {0xBC,0x22,0x00,0x80,0xC7,0x3C,0x88,0x81}}
#define ACPI_TABLE_GUID 			{0xEB9D2D30, 0x2D88, 0x11D3, {0x9A,0x16,0x00,0x90,0x27,0x3F,0xC1,0x4D}}

#define EFI_FILE_MODE_READ	   0x0000000000000001
#define EFI_FILE_MODE_WRITE	   0x0000000000000002
#define EFI_FILE_MODE_CREATE	   0x8000000000000000

#define EFI_FILE_READ_ONLY	   0x0000000000000001
#define EFI_FILE_HIDDEN		   0x0000000000000002
#define EFI_FILE_SYSTEM		   0x0000000000000004
#define EFI_FILE_RESERVED	   0x0000000000000008
#define EFI_FILE_DIRECTORY	   0x0000000000000010
#define EFI_FILE_ARCHIVE     	   0x0000000000000020
#define EFI_FILE_VALID_ATTR	   0x0000000000000037

#define EFI_MEMORY_UC              0x0000000000000001
#define EFI_MEMORY_WC              0x0000000000000002
#define EFI_MEMORY_WT              0x0000000000000004
#define EFI_MEMORY_WB              0x0000000000000008
#define EFI_MEMORY_UCE             0x0000000000000010
#define EFI_MEMORY_WP              0x0000000000001000
#define EFI_MEMORY_RP              0x0000000000002000
#define EFI_MEMORY_XP              0x0000000000004000
#define EFI_MEMORY_NV              0x0000000000008000
#define EFI_MEMORY_MORE_RELIABLE   0x0000000000010000
#define EFI_MEMORY_RO              0x0000000000020000
#define EFI_MEMORY_SP              0x0000000000040000
#define EFI_MEMORY_CPU_CRYPTO      0x0000000000080000
#define EFI_MEMORY_RUNTIME         0x8000000000000000
#define EFI_MEMORY_ISA_VALID       0x4000000000000000
#define EFI_MEMORY_ISA_MASK        0x0FFFF00000000000

#define ET_EXEC 2
#define ET_DYN  3

#define EM_AARCH64 183

#define PT_NULL    0
#define PT_LOAD    1
#define PT_DYNAMIC 2
#define PT_INTERP  3
#define PT_NOTE    4
#define PT_SHLIB   5
#define PT_PHDR    6
#define PT_TLS     7

#define PF_X  (1u << 0)
#define PF_W  (1u << 1)
#define PF_R  (1u << 2)

#define LOW_12_MASK ~(0ULL) << 12

typedef struct EFI_GUID {
	UINT32	Data1;
	UINT16	Data2;
	UINT16	Data3;
	UINT8	Data4[8];
} EFI_GUID;

typedef struct EFI_TIME {
	UINT16	Year;
	UINT8	Month;
	UINT8	Day;
	UINT8	Hour;
	UINT8	Minute;
	UINT8	Second;
	UINT8	Pad1;
	UINT32	Nanoseconds;
	INT16	TimeZone;
	UINT8	Daylight;
	UINT8	Pad2;
} EFI_TIME;

typedef struct EFI_SIMPLE_TEXT_INPUT_PROTOCOL EFI_SIMPLE_TEXT_INPUT_PROTOCOL;
typedef struct EFI_RUNTIME_SERVICES EFI_RUNTIME_SERVICES;
typedef struct EFI_DEVICE_PATH_PROTOCOL EFI_DEVICE_PATH_PROTOCOL;

// Minimal UEFI System Table header
typedef struct EFI_TABLE_HEADER {
	UINT64 Signature;
	UINT32 Revision;
	UINT32 HeaderSize;
	UINT32 CRC32;
	UINT32 Reserved;
} EFI_TABLE_HEADER;

typedef enum {
	AllocateAnyPages,
	AllocateMaxAddress,
	AllocateAddress,
	MaxAllocateType
} EFI_ALLOCATE_TYPE;

typedef enum EFI_MEMORY_TYPE{
	EfiReservedMemoryType,
	EfiLoaderCode,
	EfiLoaderData,
	EfiBootServicesCode,
	EfiBootServicesData,
	EfiRuntimeServicesCode,
	EfiRuntimeServicesData,
	EfiConventionalMemory,
	EfiUnusableMemory,
	EfiACPIReclaimMemory,
	EfiACPIMemoryNVS,
	EfiMemoryMappedIO,
	EfiMemoryMappedIOPortSpace,
	EfiPalCode,
	EfiPersistentMemory,
	EfiUnacceptedMemoryType,
	EfiMaxMemoryType
} EFI_MEMORY_TYPE;



// Minimal UEFI console-out interface
typedef struct SIMPLE_TEXT_OUTPUT_INTERFACE {
	EFI_STATUS (*Reset)(VOID* This, int ExtendedVerification);
	EFI_STATUS (*OutputString)(VOID* This, const CHAR16* String);
} SIMPLE_TEXT_OUTPUT_INTERFACE;

typedef struct EFI_MEMORY_DESCRIPTOR {
	UINT32                     Type;
	EFI_PHYSICAL_ADDRESS       PhysicalStart;
	EFI_VIRTUAL_ADDRESS        VirtualStart;
	UINT64                     NumberOfPages;
	UINT64                     Attribute;
} EFI_MEMORY_DESCRIPTOR;

// Minimal UEFI boot services 
typedef struct EFI_BOOT_SERVICES {
	EFI_TABLE_HEADER Hdr;
	VOID* RaiseTPL;
	VOID* RestoreTPL;
	// Memory
	EFI_STATUS (*AllocatePages)(EFI_ALLOCATE_TYPE Type, EFI_MEMORY_TYPE MemoryType, UINTN Pages, EFI_PHYSICAL_ADDRESS* Memory);
	EFI_STATUS (*FreePages)(EFI_PHYSICAL_ADDRESS Memory, UINTN Pages);
	EFI_STATUS (*GetMemoryMap)(UINTN* MemoryMapSize, EFI_MEMORY_DESCRIPTOR* MemoryMap, UINTN* MapKey, UINTN* DescriptorSize, UINT32* DescriptorVersion);
	EFI_STATUS (*AllocatePool)(EFI_MEMORY_TYPE PoolType, UINTN Size, VOID** Buffer);
	EFI_STATUS (*FreePool)(VOID* Buffer);
	// Events
	VOID* CreateEvent;
	VOID* SetTimer;
	VOID* WaitForEvent;
	VOID* SignalEvent;
	VOID* CloseEvent;
	VOID* CheckEvent;
	// Protocols
	VOID* InstallProtocolInterface;
	VOID* ReinstallProtocolInterface;
	VOID* UninstallProtocolInterface;
	EFI_STATUS (*HandleProtocol)(EFI_HANDLE Handle, const EFI_GUID* Protocol, VOID** Interface);
	VOID* Reserved;
	VOID* RegisterProtocolNotify;
	VOID* LocateHandle;
	VOID* LocateDevicePath;
	VOID* InstallConfigurationTable;
	// Images
	VOID* LoadImage;
	VOID* StartImage;
	VOID* Exit;
	VOID* UnloadImage;
	EFI_STATUS (*ExitBootServices)(EFI_HANDLE ImageHandle, UINTN MapKey);
	// Misc
	VOID* GetNextMonotonicCount;
	VOID* Stall;
	VOID* SetWatchdogTimer;
	// Drivers
	VOID* ConnectController;
	VOID* DisconnectController;
	// Open/Close protocol family
	EFI_STATUS (*OpenProtocol)(EFI_HANDLE Handle, const EFI_GUID* Protocol, VOID** Interface /*Optional*/, EFI_HANDLE AgentHandle, EFI_HANDLE ControllerHandle, UINT32 Attributes);
	VOID* CloseProtocol;
	VOID* OpenProtocolInformation;
	// Lookup helpers
	VOID* ProtocolsPerHandle;
	VOID* LocateHandleBuffer;
	EFI_STATUS (*LocateProtocol)(const EFI_GUID* Protocol, VOID* Registration /*Optional*/, VOID** Interface);
} EFI_BOOT_SERVICES;


// Minimal UEFI graphics interface
typedef struct EFI_PIXEL_BITMASK {
	UINT32 RedMask, GreenMask, BlueMask, ReservedMask;
} EFI_PIXEL_BITMASK;

typedef enum {
	PixelRedGreenBlueReserved8BitPerColor,
	PixelBlueGreenRedReserved8BitPerColor,
	PixelBitMask,
	PixelBltOnly,
	PixelFormatMax
} EFI_GRAPHICS_PIXEL_FORMAT;

typedef struct EFI_GRAPHICS_OUTPUT_MODE_INFORMATION {
	UINT32				Version;
	UINT32				HorizontalResolution;
	UINT32				VerticalResolution;
	EFI_GRAPHICS_PIXEL_FORMAT 	PixelFormat;
	EFI_PIXEL_BITMASK		PixelInformation;
	UINT32				PixelsPerScanLine;
} EFI_GRAPHICS_OUTPUT_MODE_INFORMATION;

typedef struct EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE {
	UINT32					  MaxMode;
	UINT32					  Mode;
	EFI_GRAPHICS_OUTPUT_MODE_INFORMATION*     Info;
	UINTN					  SizeOfInfo;
	UINT64					  FrameBufferBase;
	UINTN					  FrameBufferSize;
} EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE;

typedef struct EFI_GRAPHICS_OUTPUT_PROTOCOL {
	EFI_STATUS (*QueryMode)(void* This, UINT32 ModeNumber, UINTN* SizeOfInfo, EFI_GRAPHICS_OUTPUT_MODE_INFORMATION** Info);
	EFI_STATUS (*SetMode)(void* This, UINT32 ModeNumber);
	EFI_STATUS (*Blt)(void* This, void* BltBuffer, UINT32 BltOperation, UINTN SourceX, UINTN SourceY, UINTN DestinationX, UINTN DestinationY,
					  UINTN Width, UINTN Height, UINTN Delta);
	EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE* Mode;
} EFI_GRAPHICS_OUTPUT_PROTOCOL;


typedef struct EFI_CONFIGURATION_TABLE {
	EFI_GUID VendorGuid;
	VOID*    VendorTable;
} EFI_CONFIGURATION_TABLE;

typedef struct EFI_SYSTEM_TABLE {
	EFI_TABLE_HEADER		 Hdr;
	CHAR16*				 FirmwareVendor;
	UINT32				 FirmwareRevision;
	EFI_HANDLE			 ConsoleInHandle;
	EFI_SIMPLE_TEXT_INPUT_PROTOCOL*  ConIn; 
	EFI_HANDLE			 ConsoleOutHandle;
	SIMPLE_TEXT_OUTPUT_INTERFACE*	 ConOut; 
	EFI_HANDLE			 StandardErrorHandle;
	SIMPLE_TEXT_OUTPUT_INTERFACE*	 StdErr;
	EFI_RUNTIME_SERVICES*		 RuntimeServices;
	EFI_BOOT_SERVICES*		 BootServices;
	UINTN				 NumberOfTableEntries;
	EFI_CONFIGURATION_TABLE*	 ConfigurationTable;
} EFI_SYSTEM_TABLE;

typedef struct EFI_LOADED_IMAGE_PROTOCOL {
	UINT32			  Revision;
	EFI_HANDLE		  ParentHandle;
	EFI_SYSTEM_TABLE*	  SystemTable;
	EFI_HANDLE		  DeviceHandle;
	EFI_DEVICE_PATH_PROTOCOL* FilePath;
	VOID* 			  Reserved;
	UINT32			  LoadOptionsSize;
	VOID*			  LoadOptions;
	VOID*			  ImageBase;
	UINT64			  ImageSize;
	EFI_MEMORY_TYPE		  ImageCodeType;
	EFI_MEMORY_TYPE		  ImageDataType;
	VOID*			  Unload;
} EFI_LOADED_IMAGE_PROTOCOL;

typedef struct EFI_FILE_PROTOCOL EFI_FILE_PROTOCOL;

typedef struct EFI_FILE_PROTOCOL {
	UINT64 		Revision;
	EFI_STATUS 	(*Open)(EFI_FILE_PROTOCOL* This, EFI_FILE_PROTOCOL** NewHandle, CHAR16* FileName, UINT64 OpenMode, UINT64 Attributes);
	EFI_STATUS  	(*Close)(EFI_FILE_PROTOCOL* This);
	VOID*  		Delete;
	EFI_STATUS	(*Read)(EFI_FILE_PROTOCOL* This, UINTN* BufferSize, VOID* Buffer);
	VOID*  		Write;
	VOID*  		GetPosition;
	VOID*  		SetPosition;
	EFI_STATUS 	(*GetInfo)(EFI_FILE_PROTOCOL* This, const EFI_GUID* InformationType, UINTN* BufferSize, VOID* Buffer);
	VOID*  		SetInfo;
	VOID*  		Flush;
	VOID*  		OpenEx;
	VOID*  		ReadEx;
	VOID*  		WriteEx;
	VOID*  		FlushEx;
} EFI_FILE_PROTOCOL;

typedef struct EFI_SIMPLE_FILE_SYSTEM_PROTOCOL {
	UINT64	   Revision;
	EFI_STATUS (*OpenVolume)(struct EFI_SIMPLE_FILE_SYSTEM_PROTOCOL* This, EFI_FILE_PROTOCOL** Root);
} EFI_SIMPLE_FILE_SYSTEM_PROTOCOL;

typedef struct EFI_FILE_INFO {
	UINT64	 Size;
	UINT64	 FileSize;
	UINT64	 PhysicalSize;
	EFI_TIME CreateTime;
	EFI_TIME LastAccessTime;
	EFI_TIME ModificationTime;
	UINT64	 Attribute;
	CHAR16	 FileName[];
} EFI_FILE_INFO;

typedef struct Elf64_Ehdr {
	UINT8  e_indent[16];
	UINT16 e_type;
	UINT16 e_machine;
	UINT32 e_version;
	UINT64 e_entry;
	UINT64 e_phoff;
	UINT64 e_shoff;
	UINT32 e_flags;
	UINT16 e_ehsize;
	UINT16 e_phentsize;
	UINT16 e_phnum;
	UINT16 e_shentsize;
	UINT16 e_shnum;
	UINT16 e_shindex;
} Elf64_Ehdr;

typedef struct Elf64_Phdr {
	UINT32 p_type;
	UINT32 p_flags;
	UINT64 p_offset;
	UINT64 p_vaddr;
	UINT64 p_paddr;
	UINT64 p_filesz;
	UINT64 p_memsz;
	UINT64 p_align;
} Elf64_Phdr;

typedef struct PT_LOAD_Segment {
	UINTN 		     segmentStart;
	UINTN 		     segmentEnd;
	UINTN 		     numPages;
	EFI_MEMORY_TYPE      memoryType;
	EFI_PHYSICAL_ADDRESS pAddr;
	EFI_VIRTUAL_ADDRESS  vAddr;
	UINT64 		     dst;
	UINT64		     fileSize;
	UINT64		     memSize;
	UINT32		     flags;
} PT_LOAD_Segment;

inline BOOL guidcmp(EFI_GUID guid1, EFI_GUID guid2) {
	if (guid1.Data1 != guid2.Data1) return 1;
	if (guid1.Data2 != guid2.Data2) return 1;
	if (guid1.Data3 != guid2.Data3) return 1;
	for (UINT16 i = 0; i < 8; i++) if (guid1.Data4[i] != guid2.Data4[i]) return 1;
	return 0;
}

static inline VOID flushICacheRange(VOID* start, VOID* end) {
	UINT64 s = (UINTPTR)start;
	UINT64 e = (UINTPTR)end;

	UINT64 ctr;
	__asm__ volatile("mrs %0, ctr_el0" : "=r"(ctr));
	UINT64 dminline = 4UL << (ctr & 0xF);
	UINT64 iminline = 4UL << ((ctr >> 16) & 0xF);

	UINT64 p;
	for (p = (s & ~(dminline - 1)); p < e; p += dminline) {
		__asm__ volatile ("dc cvau, %0" :: "r"(p) : "memory");
	}
	__asm__ volatile ("dsb ish" ::: "memory");

	for (p = (s & ~(iminline - 1)); p < e; p += iminline) {
		__asm__ volatile ("ic ivau, %0" :: "r"(p) : "memory");
	}

	__asm__ volatile ("dsb ish" ::: "memory");
	__asm__ volatile ("isb");
}

