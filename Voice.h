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

char* RightTrim(char* const str, int len);

struct SampleSet
{
	unsigned char mBuf[9];

	int GetWaveTblIdx() const
	{
		unsigned short word;
		memcpy(&word, &mBuf[0], 2);

		return WDL_bswap16_if_le(word) & 511;
	}

	inline int GetNoteLimitLow() const { return mBuf[2] & 127; }
	inline int GetNoteLimitHigh() const { return mBuf[3] & 127; }
	inline int GetPitchCoarse() const { return mBuf[4] & 127; }
	inline int GetPitchFine() const { return mBuf[5] & 127; }
	inline int GetAttenuation() const { return mBuf[6] & 127; }
	inline int GetEGDecay1Rate() const { return mBuf[7] & 15; }
	inline int GetEGAttackRate() const { return mBuf[7] >> 4; }
	inline int GetEGReleaseRate() const { return mBuf[8] & 15; }
	inline int GetEGRateScale() const { return mBuf[8] >> 4; }
};

typedef int EWaveNo; enum
{
	kWaveNoSine = 0, /*
	kWaveNoGrandPno = 1,
	kWaveNoBritePno = 2,
	...
	kWaveNoBird = 138,
	kWaveNoTaikoRim = 139, */

	kNumWaveNo = 140
};

typedef int ESampleSetIdx; enum
{
	kSampleSetSine = 0, /*
	kSampleSetGrandPno = 1,
	kSampleSetBritePno = 11,
	...
	kSampleSetBird = 381,
	kSampleSetTaikoRim = 382, */

	kNumSampleSets = 383,
	kEndOfSampleSets = 511
};

struct SampleSetTbl
{
	unsigned short mBuf[kNumWaveNo + 1];

	ESampleSetIdx GetSampleSetIdx(const EWaveNo waveNo) const
	{
		assert(waveNo >= 0 && waveNo <= kNumWaveNo);
		return WDL_bswap16_if_le(mBuf[waveNo]);
	}
};

typedef int EPitchLFOWave; enum
{
	kPitchLFOTriangle = 0,
	kPitchLFOSampleHold = 1
};

typedef int EPitchEGRange; enum
{
	kPEGRangeHalf = 0,
	kPEGRange1 = 1,
	kPEGRange2 = 2,
	kPEGRange8 = 3
};

typedef int EPitchEGRate; enum
{
	kPEGRateAttack = 0,
	kPEGRateDecay1 = 1,
	kPEGRateDecay2 = 2,
	kPEGRateRelease = 3
};

typedef int EPitchEGLevel; enum
{
	kPEGLevelInit = 0,
	kPEGLevelAttack = 1,
	kPEGLevelDecay1 = 2,
	kPEGLevelDecay2 = 3,
	kPEGLevelRelease = 4
};

struct VoiceElement
{
	unsigned char mBuf[36];

	int GetWaveNo() const
	{
		return (unsigned char)(mBuf[0] << 4) | (mBuf[1] & 15);
	}

	inline int GetEGAttackRate() const { return mBuf[2] & 127; }
	inline int GetEGReleaseRate() const { return mBuf[3] & 127; }

	inline int GetLevelScaleBreakPoint(const int idx) const
	{
		assert(idx >= 0 && idx <= 3);
		return mBuf[4 + (unsigned int)idx] & 127;
	}

	int GetLevelScaleOffset(const int idx) const
	{
		assert(idx >= 0 && idx <= 3);

		const unsigned char* const buf = &mBuf[8 + ((unsigned int)idx << 1)];
		return (unsigned char)(buf[0] << 4) | (buf[1] & 15);
	}

	inline int GetPan() const { return mBuf[16] & 15; }

	inline int GetLFOSpeed() const { return mBuf[17] & 7; }
	inline int GetLFODelay() const { return mBuf[18] & 127; }
	inline int GetLFOPitchModDepth() const { return mBuf[20] & 15; }
	inline int GetLFOAmpModDepth() const { return mBuf[21] & 7; }

	inline EPitchLFOWave GetPitchLFOWave() const { return mBuf[22] & 1; }

	EPitchEGRange GetPitchEGRange() const
	{
		const int oct = mBuf[23];
		return oct <= kPEGRange8 ? oct : kPEGRangeHalf;
	}

	inline bool GetPitchEGVelocitySwitch() const { return !!(mBuf[24] & 1); }
	inline int GetPitchEGRateScale() const { return mBuf[25] & 7; }

	inline int GetPitchEGRate(const EPitchEGRate idx) const
	{
		assert(idx >= kPEGRateAttack && idx <= kPEGRateRelease);
		return mBuf[26 + (unsigned int)idx] & 63;
	}

	inline int GetPitchEGLevel(const EPitchEGLevel idx) const
	{
		assert(idx >= kPEGLevelInit && idx <= kPEGLevelRelease);
		return mBuf[30 + (unsigned int)idx] & 127;
	}

	inline int GetVelocityCurve() const { return mBuf[35] & 7; }

	void SetWaveNo(const int waveNo)
	{
		assert(waveNo >= 0 && waveNo < kNumWaveNo);

		mBuf[0] = (unsigned char)waveNo >> 4;
		mBuf[1] = waveNo & 15;
	}

	inline void SetEGAttackRate(const int rate)
	{
		assert(rate >= 49 && rate <= 79);
		mBuf[2] = rate;
	}

	inline void SetEGReleaseRate(const int rate)
	{
		assert(rate >= 49 && rate <= 79);
		mBuf[3] = rate;
	}

	inline void SetLevelScaleBreakPoint(const int idx, const int note)
	{
		assert(idx >= 0 && idx <= 3);
		assert(note >= 0 && note <= 127);

		mBuf[4 + (unsigned int)idx] = note;
	}

	void SetLevelScaleOffset(const int idx, const int ofs)
	{
		assert(idx >= 0 && idx <= 3);
		assert(ofs >= 0 && ofs <= 255);

		unsigned char* const buf = &mBuf[8 + ((unsigned int)idx << 1)];

		buf[0] = (unsigned char)ofs >> 4;
		buf[1] = ofs & 15;
	}

	inline void SetPan(const int pan)
	{
		assert(pan >= 0 && pan <= 15);
		/* assert(pan != kPanVoice); */

		mBuf[16] = pan;
	}

	inline void SetLFOSpeed(const int speed)
	{
		assert(speed >= 0 && speed <= 7);
		mBuf[17] = speed;
	}

	inline void SetLFODelay(const int delay)
	{
		assert(delay >= 0 && delay <= 127);
		mBuf[18] = delay;
	}

	inline void SetLFOPitchModDepth(const int depth)
	{
		assert(depth >= 0 && depth <= 15);
		mBuf[20] = depth;
	}

	inline void SetLFOAmpModDepth(const int depth)
	{
		assert(depth >= 0 && depth <= 7);
		mBuf[21] = depth;
	}

	inline void SetPitchLFOWave(const EPitchLFOWave wave)
	{
		assert(wave == kPitchLFOTriangle || wave == kPitchLFOSampleHold);
		mBuf[22] = wave;
	}

	inline void SetPitchEGRange(const EPitchEGRange oct)
	{
		assert(oct >= kPEGRangeHalf && oct <= kPEGRange8);
		mBuf[23] = oct;
	}

	inline void SetPitchEGVelocitySwitch(const bool disable)
	{
		mBuf[24] = disable;
	}

	inline void SetPitchEGRateScale(const int scale)
	{
		assert(scale >= 0 && scale <= 7);
		mBuf[25] = scale;
	}

	inline void SetPitchEGRate(const EPitchEGRate idx, const int rate)
	{
		assert(idx >= kPEGRateAttack && idx <= kPEGRateRelease);
		assert(rate >= 0 && rate <= 63);

		mBuf[26 + (unsigned int)idx] = rate;
	}

	inline void SetPitchEGLevel(const EPitchEGLevel idx, const int level)
	{
		assert(idx >= kPEGLevelInit && idx <= kPEGLevelRelease);
		assert(level >= 0 && level <= 127);

		mBuf[30 + (unsigned int)idx] = level;
	}

	inline void SetVelocityCurve(const int curve)
	{
		assert(curve >= 0 && curve <= 7);
		mBuf[35] = curve;
	}
};

typedef int EVoiceMode; enum
{
	kVoiceModeSingle = 0,
	kVoiceModeDual = 1
};

typedef int EVoiceElement; enum
{
	kVoiceElement1 = 0,
	kVoiceElement2 = 1
};

typedef int EPitchRateScale; enum
{
	kPitchRateScale100 = 0,
	kPitchRateScale50 = 1,
	kPitchRateScale20 = 2,
	kPitchRateScale10 = 3,
	kPitchRateScale5 = 4,
	kPitchRateScale0 = 5
};

enum
{ /*
	kNoteQuadrupleLowC = 0,
	... */
	kNoteMiddleC = 60/*,
	...
	kNoteQuadrupleHighG = 127 */
};

struct VoiceCommon
{
	unsigned char mBuf[96];

	void Init();

	inline EVoiceMode GetVoiceMode() const { return mBuf[0] & 1; }

	inline int GetLevel(const EVoiceElement elem) const
	{
		assert(elem == kVoiceElement1 || elem == kVoiceElement2);
		return mBuf[1 + (unsigned int)elem] & 127;
	}

	inline int GetDetune(const EVoiceElement elem) const
	{
		assert(elem == kVoiceElement1 || elem == kVoiceElement2);
		return mBuf[3 + (unsigned int)elem] & 127;
	}

	inline int GetPortamentoTime() const { return mBuf[5] & 127; }

	inline int GetModLFOPitchDepth() const { return mBuf[6] & 15; }
	inline int GetAftertouchLFOPitchDepth() const { return mBuf[8] & 15; }

	EPitchRateScale GetPitchRateScale(const EVoiceElement elem) const
	{
		assert(elem == kVoiceElement1 || elem == kVoiceElement2);

		const int scale = mBuf[10 + ((unsigned int)elem << 2)];
		return wdl_min(scale, kPitchRateScale0);
	}

	inline int GetPitchRateScaleCenter(const EVoiceElement elem) const
	{
		assert(elem == kVoiceElement1 || elem == kVoiceElement2);
		return mBuf[11 + ((unsigned int)elem << 2)] & 127;
	}

	inline int GetNoteShift(const EVoiceElement elem) const
	{
		assert(elem == kVoiceElement1 || elem == kVoiceElement2);
		return mBuf[12 + (unsigned int)elem] & 127;
	}

	// Returns const char buf[8] space padded, *without* null char.
	inline const char* GetName() const { return (const char*)&mBuf[16]; }

	// Right trims spaces, appends null char.
	char* GetName(char buf[9]) const;

	const VoiceElement* GetElement(const EVoiceElement elem) const
	{
		assert(elem == kVoiceElement1 || elem == kVoiceElement2);
		return (const VoiceElement*)&mBuf[24 + ((unsigned int)elem * 36)];
	}

	VoiceElement* GetElement(const EVoiceElement elem)
	{
		return (VoiceElement*)((const VoiceCommon*)this)->GetElement(elem);
	}

	inline void SetVoiceMode(const EVoiceMode mode)
	{
		assert(mode == kVoiceModeSingle || mode == kVoiceModeDual);
		mBuf[0] = mode;
	}

	inline void SetLevel(const EVoiceElement elem, const int level)
	{
		assert(elem == kVoiceElement1 || elem == kVoiceElement2);
		assert(level >= 0 && level <= 127);

		mBuf[1 + (unsigned int)elem] = level;
	}

	inline void SetDetune(const EVoiceElement elem, const int detune)
	{
		assert(elem == kVoiceElement1 || elem == kVoiceElement2);
		assert(detune >= 32 && elem <= 95);

		mBuf[3 + (unsigned int)elem] = detune;
	}

	inline void SetPortamentoTime(const int time)
	{
		assert(time >= 0 && time <= 127);
		mBuf[5] = time;
	}

	inline void SetModLFOPitchDepth(const int depth)
	{
		assert(depth >= 0 && depth <= 15);
		mBuf[6] = depth;
	}

	inline void SetAftertouchLFOPitchDepth(const int depth)
	{
		assert(depth >= 0 && depth <= 15);
		mBuf[8] = depth;
	}

	inline void SetPitchRateScale(const EVoiceElement elem, const EPitchRateScale scale)
	{
		assert(elem == kVoiceElement1 || elem == kVoiceElement2);
		assert(scale >= kPitchRateScale100 && scale <= kPitchRateScale0);

		mBuf[10 + ((unsigned int)elem << 2)] = scale;
	}

	inline void SetPitchRateScaleCenter(const EVoiceElement elem, const int note)
	{
		assert(elem == kVoiceElement1 || elem == kVoiceElement2);
		assert(note >= 0 && note <= 127);

		mBuf[11 + ((unsigned int)elem << 2)] = note;
	}

	inline void SetNoteShift(const EVoiceElement elem, const int shift)
	{
		assert(elem == kVoiceElement1 || elem == kVoiceElement2);
		assert(shift >= 40 && shift <= 88);

		mBuf[12 + (unsigned int)elem] = shift;
	}

	void SetName(const char* name);

	// Returns char buf[8] space padded, *without* null char.
	inline char* GetName() { return (char*)&mBuf[16]; }
};

enum
{
	kProgramGrandPno = 0/*,
	kProgramBritePno = 1,
	...
	kProgramApplause = 126,
	kProgramGunshot = 127 */
};

enum
{
	kVoiceIdxGrandPno = 0, /*
	kVoiceIdxBritePno = 1,
	...
	kVoiceIdxTimpani2 = 190,
	kVoiceIdxHvyBass = 191, */
	kVoiceIdxOff = 255,

	kNumVoices = 192
};

struct VoiceBank
{
	unsigned char mBuf[256];

	int GetVoiceIdx(const int prog) const
	{
		assert(prog >= 0 && prog <= 127);

		const unsigned char* const buf = &mBuf[(unsigned int)prog << 1];
		return (unsigned char)(buf[0] << 4) | (buf[1] & 15);
	}
};

typedef int EVoiceBankIdx; enum
{
	kVoiceBankInternal = -1,
	kVoiceBankGeneralMidi = 0,
	kVoiceBankDiskOrchestra = 1,
	kVoiceBankCM64Parts1To9 = 2,

	kVoiceBankCM64Parts11To16 = 3,
	kVoiceBankDrums = 4,

	kNumVoiceBanks = 5
};

struct VoiceBankTbl
{
	unsigned char mBuf[128];

	inline EVoiceBankIdx GetVoiceBankIdx(const int bank) const
	{
		assert(bank >= 0 && bank <= 127);
		return (signed char)mBuf[bank];
	}
};

} // namespace TG101
