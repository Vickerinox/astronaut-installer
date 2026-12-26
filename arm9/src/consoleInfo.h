#ifndef CONSOLE_INFO_H
#define CONSOLE_INFO_H

#include <array>
#include <cstdint>
#include <string>

#include "sha1digest.h"
#include "nocashFooter.h"

struct consoleInfo {

	// TMD pointed to by HWINFO has the SHA1 of a patched TMD
	bool tmdPatched{false};
	// TMD pointed to by HWINFO is an incorrect size or no matching SHA1
	bool tmdInvalid{false};
	// TMD pointed to by HWINFO exists on the filesystem
	bool tmdFound{false};
	// TMD pointed to by HWINFO is in an unmodified state (i.e, its 520 bytes long and verified by SHA1)
	bool tmdGood{false};
	
	// Console has nonzero SCFG_OP register
	bool isDebugConsole{false};
	// Console is of region 0x41 (ALL) or 0xFF (INVALID)
	bool isDebugRegion{false};
	// Console has a HNAA TMD with size larger than 520
	bool hasModdedHNAAtmd{false};
	// Console is missing Nocash Footer
	bool needsNocashFooterToBeWritten{false};
	
	uint32_t launcherVersion{0};
	std::string launcherTmdPath;
	std::string launcherAppPath;
	std::array<uint8_t, 520> recoveryTmdData;
	Sha1Digest recoveryTmdDataSha;
	NocashFooter nocashFooter;
	bool isStockTmd() const {
		if(isDebugConsole || isDebugRegion) {
			return !hasModdedHNAAtmd;
		}
		return tmdGood;
	}
};

#endif
