#include "../../bootloader/include/utils.c"

typedef struct RSDP {
	CHAR8    Signature[8];
	UINT8    Checksum;
	CHAR8  	 OEMID[6];
	UINT8    Revision;
	UINT32   RsdtAddress;
	UINT32   Length;
	UINT64   XsdtAddress;
	UINT8    ExtendedChecksum;
	UINT8    Reserved[3];
} RSDP;

typedef struct ACPISDTHeader {
	UINT8  Signature[4];
	UINT32 Length;
	UINT8  Revision;
	UINT8  Checksum;
	UINT8  OEMID[6];
	UINT8  OEMTableID[8];
	UINT32 OEMRevision;
	UINT32 CreatorID;
	UINT32 CreatorRevision;
} ACPISDTHeader;

typedef struct XSDT XSDT;

typedef struct XSDT {
	ACPISDTHeader Hdr;
	UINT64        Entries[];
} XSDT;

typedef struct FrameBuffer {
	UINT64 	    		  BasePAddr;
	UINT32 	    		  Width;
	UINT32 	    		  Height;
	UINT32 	    		  Pitch;
	EFI_GRAPHICS_PIXEL_FORMAT Format;
} FrameBuffer;

typedef struct MemoryMapInfo {
	VOID*     MMap;
	UINT64    Size;
	UINT64    DescSize;
	UINT64    DescVersion;
} MemoryMapInfo;

typedef struct Segment {
	UINT64 PAddr;
	UINT64 VAddr;
	UINT64 FilesSize;
	UINT64 MemSize;
	UINT32 Flags;
} Segment;

typedef struct BootInfo {
	UINT32	      Version;
	UINT64	      Size;
	FrameBuffer   GraphicsInfo;
	MemoryMapInfo MMapInfo;
	RSDP	      rdsp;
	UINT32	      SegmentCount;
	Segment	      Segments[16];
	UINT64 	      LoadBase;
	UINT64	      CMDLinePAddr;
	UINT32	      CMDLineLen;
	UINT32	      SMBiosPresent;
	UINT64	      SMBiosPaddr;
} BootInfo;

static inline UINT8 doRSDPChecksum(RSDP* rsdp) {
	UINT8* r = (UINT8*)rsdp;
	UINT8 sum = 0;

	for (UINTN i = 0; i < 20; i++) {
		sum += r[i];
	}
	return sum == 0 ? 0 : 1;
}

static inline UINT8 doExtendedRSDPChecksum(RSDP* rsdp) {
	UINT8* r = (UINT8*)rsdp;
	UINT8 sum = 0;

	for (UINTN i = 0; i < rsdp->Length; i++) {
		sum += r[i];
	}
	return sum == 0 ? 0 : 1;
}
