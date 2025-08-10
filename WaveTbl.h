// Copyright (C) 2022-2025 Theo Niessink <theo@taletn.com>
// This work is free. You can redistribute it and/or modify it under the
// terms of the Do What The Fuck You Want To Public License, Version 2,
// as published by Sam Hocevar. See http://www.wtfpl.net/ for more details.

#pragma once

#include <assert.h>
#include <string.h>

#include "WDL/heapbuf.h"
#include "WDL/mutex.h"
#include "WDL/ptrlist.h"
#include "WDL/resample.h"
#include "WDL/wdlendian.h"
#include "WDL/wdltypes.h"

namespace TG101 {

typedef int ESampleFormat; enum
{ /*
	kSampleFormat8Bit = 0,
	kSampleFormat16Bit = 2, */
	kSampleFormat12Bit = 3
};

struct WaveTblHeader
{
	unsigned char mBuf[12];

	bool IsNull() const
	{
		unsigned int word;
		memcpy(&word, &mBuf[0], 4);

		return !word;
	}

	inline ESampleFormat GetSampleFormat() const
	{
		return mBuf[0] >> 6;
	}

	int GetStartAddress() const
	{
		unsigned int word;
		memcpy(&word, &mBuf[0], 4);

		const int addr = (WDL_bswap32_if_le(word) << 2) >> 10;
		return addr;
	}

	int GetLoopAddress() const
	{
		unsigned short word;
		memcpy(&word, &mBuf[3], 2);

		const int ofs = WDL_bswap16_if_le(word);
		return ofs;
	}

	int GetEndAddress() const
	{
		unsigned short word;
		memcpy(&word, &mBuf[5], 2);

		word = -(short)WDL_bswap16_if_le(word);

		const int len = word;
		return len;
	}

	static inline bool IsLoopable(const int loop, const int end)
	{
		return loop < end;
	}

	// Returns true if format, start, loop, and end address are equal.
	bool IsEquivalent(const WaveTblHeader* const header) const
	{
		WDL_UINT64 a, b;

		memcpy(&a, &mBuf[0], 8);
		memcpy(&b, &header->mBuf[0], 8);

		WDL_UINT64 diff = a ^ b;

		#ifdef WDL_BIG_ENDIAN
		diff >>= 8;
		#else // WDL_LITTLE_ENDIAN
		diff <<= 8;
		#endif

		return !diff;
	}

	inline int GetLFOSpeed() const { return (mBuf[7] >> 4) & 7; }
	inline int GetVibratoDepth() const { return mBuf[7] & 7; }

	inline int GetEGAttackRate() const { return mBuf[8] >> 4; }
	inline int GetEGDecay1Rate() const { return mBuf[8] & 15; }
	inline int GetEGDecay2Rate() const { return mBuf[9] & 15; }
	inline int GetEGDecayLevel() const { return mBuf[9] >> 4; }
	inline int GetEGReleaseRate() const { return mBuf[10] & 15; }

	inline int GetEGRateScale() const { return mBuf[10] >> 4; }
	inline int GetTremoloDepth() const { return mBuf[11] & 7; }
};

class WaveTbl
{
public:
	WaveTbl();

	static float GetSample(const float* samplePtr, double pos);

	static inline int GetSize() { return 2*1024*1024; }
	static inline const unsigned char* GetHash() { return mHash; }

	// Returns true on success, or false on failure.
	bool LoadFile(const char* filename, const void* hash = NULL, WDL_Mutex* mutex = NULL);
	inline bool GetStatus() const { return !!mDataPtr; }

	const WaveTblHeader* GetHeader(const int idx) const
	{
		assert(GetStatus() == true);
		assert(idx >= 0 && idx < kNumWaves);

		return (const WaveTblHeader*)GetDataPtr(idx * sizeof(WaveTblHeader::mBuf));
	}

	// Returns true on success, or false on failure.
	bool Resample(double sampleRate, WDL_Mutex* mutex = NULL);
	inline bool IsResampled() const { return !!mSamplePtr; }

	inline const float* GetSamplePtr(const int idx) const
	{
		assert(IsResampled() == true);
		assert(idx >= 0 && idx < kNumWaves);

		return mSamplePtr[(unsigned int)idx];
	}

	inline double GetSampleRate() const { return mSampleRate; }
	static inline double GetNativeSampleRate() { return mNativeSampleRate; }

	#ifndef NDEBUG
	void DumpSampleBuf(const char* filename, double sampleRate = 0.0);
	#endif

private:
	static const int kNumWaves = 512;

	struct ResampleCache
	{
		int mSampleRate;
		float* mSamplePtr[kNumWaves];
		WDL_TypedBuf<float> mSampleBuf;
	};

	inline const unsigned char* GetDataPtr(const int ofs = 0) const
	{
		assert(GetStatus() == true);
		assert(ofs >= 0 && ofs < GetSize());

		return &mDataPtr[(unsigned int)ofs];
	}

	static void FixLoopAddress(unsigned char* dataPtr);

	bool FindSampleRate(double sampleRate);
	bool AddSampleRate(double sampleRate);

	int GetSampleBufSize(float* samplePtr[kNumWaves], double sampleRate);

	int RenderWave(float* buf, const WaveTblHeader* header, bool resample = false, double sampleRate = 0.0);
	int ResampleWave(float* buf, const unsigned char* src, int loop, int end, double sampleRate);
	static int ConvertWave(float* buf, const unsigned char* src, int loop, int end);

	/* static int DecodeSample8Bit(const unsigned char* src, int pos);
	static int DecodeSample16Bit(const unsigned char* src, int pos); */

	static void DecodeSample12Bit(int* dest, const unsigned char* src, int pos);
	static int DecodeSample12Bit(const unsigned char* src, int pos, int odd);

	const unsigned char* mDataPtr;
	const float* const* mSamplePtr;

	double WDL_FIXALIGN mSampleRate;
	WDL_Resampler WDL_FIXALIGN mResampler;

	static WDL_HeapBuf mDataBuf;
	static WDL_PtrList_DeleteOnDestroy<ResampleCache> mResampleCache;

	static const double mNativeSampleRate;
	static const unsigned char mHash[];

	static const int kFixLoopTblSize = 64;
	static const unsigned short mFixLoopTbl[kFixLoopTblSize];
}
WDL_FIXALIGN;

} // namespace TG101
