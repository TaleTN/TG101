// Copyright (C) 2022-2024 Theo Niessink <theo@taletn.com>
// This work is free. You can redistribute it and/or modify it under the
// terms of the Do What The Fuck You Want To Public License, Version 2,
// as published by Sam Hocevar. See http://www.wtfpl.net/ for more details.

#pragma once

#include <assert.h>
#include "WDL/wdltypes.h"

namespace TG101 {

enum
{
	kPartDrums = 0, /*
	kPart1 = 1,
	...
	kPart9 = 9,
	kPart10 = kPartDrums,
	kPart11 = 10,
	...
	kPart16 = 15 */

	kNumParts = 16
};

enum
{ /*
	kMidiChannel1 = 0,
	...
	kMidiChannel16 = 15, */
	kMidiChannelOff = 16,

	kNumMidiChannels = 16
};

enum
{
	kPanCenter = 0, /*
	kPanRight1 = 1,
	...
	kPanRight7 = 7, */
	kPanVoice  = 8/*,
	kPanLeft7  = 9,
	...
	kPanLeft1  = 15 */
};

struct MultiPart
{
	unsigned char mBuf[24];

	void Init();

	inline int GetVoiceBank() const { return mBuf[0] & 127; }
	inline int GetProgram() const { return mBuf[1] & 127; }

	int GetMidiChannel() const
	{
		const int byte = mBuf[2], nibble = byte & 15;
		return byte == kMidiChannelOff ? byte : nibble;
	}

	inline bool GetPolyMode() const { return !!mBuf[3]; }

	int GetDetune() const
	{
		return (unsigned char)(mBuf[4] << 4) | (mBuf[5] & 15);
	}

	inline int GetNoteShift() const { return mBuf[6] & 127; }

	inline int GetVolume() const { return mBuf[7] & 127; }
	inline int GetVelocitySense() const { return mBuf[8] & 15; }
	inline int GetPan() const { return mBuf[9] & 15; }

	inline int GetNoteLimitLow() const { return mBuf[10] & 127; }
	inline int GetNoteLimitHigh() const { return mBuf[11] & 127; }

	int GetReverbSendDepth() const
	{
		const int depth = mBuf[12];
		return wdl_min(depth, 8);
	}

	inline int GetLFOSpeed() const { return mBuf[13] & 127; }
	inline int GetLFODepth() const { return mBuf[14] & 127; }
	inline int GetLFODelay() const { return mBuf[15] & 127; }

	inline int GetEGAttackRate() const { return mBuf[16] & 127; }
	inline int GetEGReleaseRate() const { return mBuf[17] & 127; }

	int GetPitchBendRange() const
	{
		const int range = mBuf[18];
		return wdl_min(range, 24);
	}

	inline int GetModLFOPitchDepth() const { return mBuf[19] & 15; }
	inline int GetAftertouchPitchControl() const { return mBuf[21] & 127; }
	inline int GetAftertouchLFOPitchDepth() const { return mBuf[22] & 15; }

	inline void SetVoiceBank(const int bank)
	{
		assert(bank >= 0 && bank <= 127);
		mBuf[0] = bank;
	}

	inline void SetProgram(const int prog)
	{
		assert(prog >= 0 && prog <= 127);
		mBuf[1] = prog;
	}

	inline void SetMidiChannel(const int midiCh)
	{
		assert(midiCh >= 0 && midiCh <= kMidiChannelOff);
		mBuf[2] = midiCh;
	}

	inline void SetPolyMode(const bool mode)
	{
		mBuf[3] = mode;
	}

	void SetDetune(int detune)
	{
		assert(detune >= 28 && detune <= 228);

		mBuf[4] = (unsigned char)detune >> 4;
		mBuf[5] = detune & 15;
	}

	inline void SetNoteShift(const int shift)
	{
		assert(shift >= 40 && shift <= 88);
		mBuf[6] = shift;
	}

	inline void SetVolume(const int vol)
	{
		assert(vol >= 0 && vol <= 127);
		mBuf[7] = vol;
	}

	inline void SetVelocitySense(const int sense)
	{
		assert(sense >= 0 && sense <= 15);
		mBuf[8] = sense;
	}

	inline void SetPan(const int pan)
	{
		assert(pan >= 0 && pan <= 15);
		mBuf[9] = pan;
	}

	inline void SetNoteLimitLow(const int note)
	{
		assert(note >= 0 && note <= 127);
		mBuf[10] = note;
	}

	inline void SetNoteLimitHigh(const int note)
	{
		assert(note >= 0 && note <= 127);
		mBuf[11] = note;
	}

	inline void SetReverbSendDepth(const int depth)
	{
		assert(depth >= 0 && depth <= 8);
		mBuf[12] = depth;
	}

	inline void SetLFOSpeed(const int speed)
	{
		assert(speed >= 57 && speed <= 71);
		mBuf[13] = speed;
	}

	inline void SetLFODepth(const int depth)
	{
		assert(depth >= 49 && depth <= 79);
		mBuf[14] = depth;
	}

	inline void SetLFODelay(const int delay)
	{
		assert(delay >= 0 && delay <= 127);
		mBuf[15] = delay;
	}

	inline void SetEGAttackRate(const int rate)
	{
		assert(rate >= 57 && rate <= 71);
		mBuf[16] = rate;
	}

	inline void SetEGReleaseRate(const int rate)
	{
		assert(rate >= 57 && rate <= 71);
		mBuf[17] = rate;
	}

	inline void SetPitchBendRange(const int range)
	{
		assert(range >= 0 && range <= 24);
		mBuf[18] = range;
	}

	inline void SetModLFOPitchDepth(const int depth)
	{
		assert(depth >= 0 && depth <= 15);
		mBuf[19] = depth;
	}

	inline void SetAftertouchPitchControl(const int control)
	{
		assert(control >= 40 && control <= 88);
		mBuf[21] = control;
	}

	inline void SetAftertouchLFOPitchDepth(const int depth)
	{
		assert(depth >= 0 && depth <= 15);
		mBuf[22] = depth;
	}
};

} // namespace TG101
