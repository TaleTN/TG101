// Copyright (C) 2022-2024 Theo Niessink <theo@taletn.com>
// This work is free. You can redistribute it and/or modify it under the
// terms of the Do What The Fuck You Want To Public License, Version 2,
// as published by Sam Hocevar. See http://www.wtfpl.net/ for more details.

#pragma once

#include <assert.h>
#include <string.h>

#include "WDL/wdlendian.h"
#include "WDL/wdltypes.h"

namespace TG101 {

enum
{
	kDrumNoteMin = 27,
	kDrumNoteMax = 108,

	kNumDrumNotes = kDrumNoteMax - kDrumNoteMin + 1
};

struct DrumSetup
{
	unsigned char mBuf[3];

	void Init()
	{
		SetLevel(127);
		SetPan(0);
		SetReverbDepth(4);
	}

	inline int GetLevel() const { return mBuf[0] & 127; }
	inline int GetPan() const { return mBuf[1] & 15; }

	int GetReverbDepth() const
	{
		const int depth = mBuf[2];
		return wdl_min(depth, 8);
	}

	inline void SetLevel(const int level)
	{
		assert(level >= 0 && level <= 127);
		mBuf[0] = level;
	}

	inline void SetPan(const int pan)
	{
		assert(pan >= 0 && pan <= 15);
		/* assert(pan != kPanVoice); */

		mBuf[1] = pan;
	}

	inline void SetReverbDepth(const int depth)
	{
		assert(depth >= 0 && depth <= 8);
		mBuf[2] = depth;
	}
};

struct DrumSound
{
	unsigned char mBuf[6];

	int GetWaveTblIdx() const
	{
		unsigned short word;
		memcpy(&word, &mBuf[0], 2);

		return WDL_bswap16_if_le(word) & 511;
	}

	inline int GetPitchCoarse() const { return (signed char)mBuf[2]; }
	inline int GetPitchFine() const { return mBuf[3] & 127; }

	inline int GetAttenuation() const { return mBuf[4] & 127; }
	inline int GetPan() const { return mBuf[5] & 15; }
	inline int GetReverbDepth() const { return mBuf[5] >> 4; }
};

typedef int EDrumSoundIdx; enum
{ /*
	kDrumSoundScratchPush = 0,
	kDrumSoundScratchPull = 1,
	...
	kDrumSoundQuijada = 272,
	kDrumSoundCM64Claves = 273, */
	kDrumSoundOff = 511,

	kNumDrumSounds = 274
};

struct DrumKit
{
	unsigned char mBuf[256];

	EDrumSoundIdx GetDrumSoundIdx(const int note) const
	{
		assert(note >= 0 && note <= 127);

		unsigned short word;
		memcpy(&word, &mBuf[(unsigned int)note << 1], 2);

		return WDL_bswap16_if_le(word) & 511;
	}
};

typedef int EDrumKitIdx; enum
{
	kDrumKitNone = -1,
	kDrumKitStandard = 0,
	kDrumKitRoom = 1,
	kDrumKitPower = 2,
	kDrumKitElectronic = 3,
	kDrumKitAnalog = 4,
	kDrumKitJazz = kDrumKitStandard,
	kDrumKitBrush = 5,
	kDrumKitOrchestra = 6,
	kDrumKitClavinova = 7,
	kDrumKitRX = 8,
	kDrumKitCM64 = 9,

	kNumDrumKits = 10
};

struct DrumBank
{
	unsigned char mBuf[128];

	inline EDrumKitIdx GetDrumKitIdx(const int prog) const
	{
		assert(prog >= 0 && prog <= 127);
		return (signed char)mBuf[prog];
	}
};

} // namespace TG101
