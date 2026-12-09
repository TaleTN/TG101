// Copyright (C) 2022-2026 Theo Niessink <theo@taletn.com>
// This work is free. You can redistribute it and/or modify it under the
// terms of the Do What The Fuck You Want To Public License, Version 2,
// as published by Sam Hocevar. See http://www.wtfpl.net/ for more details.

#pragma once

#include "Drums.h"
#include "Firmware.h"
#include "MultiPart.h"
#include "Reverb.h"
#include "System.h"
#include "Voice.h"
#include "WaveGen.h"
#include "WaveTbl.h"

#include <assert.h>
#include "WDL/wdltypes.h"

namespace TG101 {

typedef int EMidiStatus; enum
{
	kMidiNoteOff = 0,
	kMidiNoteOn = 1,
	kMidiPolyAftertouch = 2,
	kMidiControlChange = 3,
	kMidiProgramChange = 4,
	kMidiChannelAftertouch = 5,
	kMidiPitchBend = 6,
	kMidiSystemMsg = 7
};

typedef int EParamChange; enum
{
	kParamChangeNone = 0,

	kParamGeneralMidiModeOn,
	kParamProgramChange,

	kParamChannelPortamentoTime,
	kParamChannelVolume,
	kParamChannelPan,
	kParamChannelReverbDepth,
	kParamChannelPitchBendRange,
	kParamChannelDetune,
	kParamChannelNoteShift,
	kParamChannelPolyMode,

	// System
	kParamMasterTune,
	kParamTranspose,
	kParamDeviceNo,
	kParamEnableSysEx,
	kParamEnableProgramChange,
	kParamEnableControlChange,
	kParamSoundModuleMode,
	kParamMasterVolume,
	kParamVelocityMeter,

	// MultiCommon
	kParamReverbType,
	kParamReverbTime,
	kParamReverbOutputLevel,

	// MultiPart
	kParamPartProgram,
	kParamPartMidiChannel,
	kParamPartPolyMode,
	kParamPartDetune,
	kParamPartNoteShift,
	kParamPartVolume,
	kParamPartVelocitySense,
	kParamPartPan,
	kParamPartNoteLimitLow,
	kParamPartNoteLimitHigh,
	kParamPartReverbDepth,
	kParamPartLFOSpeed,
	kParamPartLFODepth,
	kParamPartLFODelay,
	kParamPartEGAttackRate,
	kParamPartEGReleaseRate,
	kParamPartPitchBendRange,
	kParamPartModLFOPitchDepth,
	kParamPartAftertouchPitchControl,
	kParamPartAftertouchLFOPitchDepth,

	// DrumSetup
	kParamDrumLevel,
	kParamDrumPan,
	kParamDrumReverbDepth,

	// VoiceCommon
	kParamVoiceMode,
	kParamElementLevel,
	kParamElementDetune,
	kParamVoicePortamentoTime,
	kParamVoiceModLFOPitchDepth,
	kParamVoiceAftertouchLFOPitchDepth,
	kParamElementPitchRateScale,
	kParamElementPitchRateScaleCenter,
	kParamElementNoteShift,
	kParamVoiceName,

	// VoiceElement
	kParamElementWaveNo,
	kParamElementEGAttackRate,
	kParamElementEGReleaseRate,
	kParamElementLevelScaleBreakPoint,
	kParamElementLevelScaleOffset,
	kParamElementPan,
	kParamElementLFOSpeed,
	kParamElementLFODelay,
	kParamElementLFOPitchModDepth,
	kParamElementLFOAmpModDepth,
	kParamElementPitchLFOWave,
	kParamElementPitchEGRange,
	kParamElementPitchEGVelocitySwitch,
	kParamElementPitchEGRateScale,
	kParamElementPitchEGRate,
	kParamElementPitchEGLevel,
	kParamElementVelocityCurve,

	kParamUnserializeState,
	kParamDiskMusicOn,

	kNumParamChanges
};

typedef int EParamChangeFlags; enum
{
	kParamFlagPartMidiChannel = 1
};

class Engine
{
public:
	Engine();

	// Returns true on success, or false on failure.
	bool LoadFirmware(const char* filename, const void* sha1 = NULL, WDL_Mutex* mutex = NULL);
	bool LoadWaveTbl(const char* filename, const void* sha1 = NULL, WDL_Mutex* mutex = NULL);

	inline const Firmware* GetFirmware() const { return &mFirmware; }

	bool SetSampleRate(double sampleRate, WDL_Mutex* mutex = NULL);
	inline bool GetStatus() const { return mWaveTbl.IsResampled(); }

	void Reset();

	void ProcessAudio(float* outL, float* outR, int nFrames);
	void ProcessAudio(double* outL, double* outR, int nFrames);

	// Returns EMidiStatus, or negative value if invalid.
	EMidiStatus ProcessMidiMsg(const unsigned char msg[3]);

	void NoteOff(int midiCh, int note);
	void NoteOn(int midiCh, int note, int velocity);
	void ControlChange(int midiCh, int cc, int value);
	void ProgramChange(int midiCh, int prog, bool paramChange = false);
	void ChannelAftertouch(int midiCh, int value);
	void PitchBend(int midiCh, int value);

	// Control Change
	void SetBankSelect(int midiCh, int value);
	void SetModWheel(int midiCh, int value);
	void SetPortamentoTime(int midiCh, int value, bool paramChange = false);
	void SetDataEntryMSB(int ch, int value, bool paramChange = false);
	void SetVolume(int midiCh, int value, bool paramChange = false);
	void SetPan(int midiCh, int value, bool paramChange = false);
	void SetExpression(int midiCh, int value);
	void SetDataEntryLSB(int ch, int value, bool paramChange = false);
	void SetHold1(int midiCh, int value);
	void SetPortamento(int midiCh, int value);
	void SetReverbDepth(int midiCh, int value, bool paramChange = false);
	void SetRegisteredParamLSB(int midiCh, int value);
	void SetRegisteredParamMSB(int midiCh, int value);

	void AllSoundOff(int midiCh, int value = 0);
	void ResetAllControllers(int midiCh, int value = 0);
	void AllNotesOff(int midiCh, int value = 0);
	void MonoModeOn(int midiCh, int value = 0, bool paramChange = false);
	void PolyModeOn(int midiCh, int value = 0, bool paramChange = false);

	// Returns false on illegal data, or true otherwise.
	bool ProcessSysEx(const void* buf, int size);

	void GeneralMidiModeOn(bool paramChange = false);
	void AllParametersReset(bool paramChange = false);

	inline System* GetSystem()
	{
		assert(GetStatus() == true);
		return &mSystem;
	}

	void SetMasterTune(int detune); /*
	void GetSystem()->SetTranspose(int shift);
	void GetSystem()->SetDeviceNo(int devNo);
	void GetSystem()->SetEnable(EEnableMidiMsg idx, bool enable); */
	void SetSoundModuleMode(ESoundModuleMode mode);
	void SetMasterVolume(int vol); /*
	void GetSystem()->SetVelocityMeter(EVelocityMeter meter); */

	inline MultiCommon* GetMultiCommon()
	{
		assert(GetStatus() == true);
		return &mMultiCommon;
	}

	void SetReverbType(EReverbType type);

	inline MultiPart* GetMultiPart(const int partNo)
	{
		assert(GetStatus() == true);
		assert(partNo >= 0 && partNo < kNumParts);

		return &mMultiPart[(unsigned int)partNo];
	}

	void SetPartProgram(int partNo, int bank, int prog, bool paramChange = false);

	void SetPartMidiChannel(int partNo, int midiCh);
	void SetPartPolyMode(int partNo, bool mode);
	void SetPartDetune(int partNo, int detune); /*
	void GetMultiPart(int partNo)->SetNoteShift(int shift); */
	void SetPartVolume(int partNo, int vol); /*
	void GetMultiPart(int partNo)->SetVelocitySense(int sense); */
	void SetPartPan(int partNo, int pan); /*
	void GetMultiPart(int partNo)->SetNoteLimitLow(int note);
	void GetMultiPart(int partNo)->SetNoteLimitHigh(int note);
	void GetMultiPart(int partNo)->SetReverbSendDepth(int depth);
	void GetMultiPart(int partNo)->SetLFOSpeed(int speed);
	void GetMultiPart(int partNo)->SetLFODepth(int depth);
	void GetMultiPart(int partNo)->SetLFODelay(int delay);
	void GetMultiPart(int partNo)->SetEGAttackRate(int rate);
	void GetMultiPart(int partNo)->SetEGReleaseRate(int rate);
	void GetMultiPart(int partNo)->SetPitchBendRange(int range);
	void GetMultiPart(int partNo)->SetModLFOPitchDepth(int depth);
	void GetMultiPart(int partNo)->SetAftertouchPitchControl(int control);
	void GetMultiPart(int partNo)->SetAftertouchLFOPitchDepth(int depth); */

	inline DrumSetup* GetDrumSetup(const int note)
	{
		assert(GetStatus() == true);
		assert(note >= kDrumNoteMin && note <= kDrumNoteMax);

		const unsigned int inst = note - kDrumNoteMin;
		return &mDrumSetup[inst];
	} /*

	void GetDrumSetup(int note)->SetLevel(int level);
	void GetDrumSetup(int note)->SetPan(int pan);
	void GetDrumSetup(int note)->SetReverbDepth(int depth); */

	inline VoiceCommon* GetVoiceCommon(const int prog)
	{
		assert(GetStatus() == true);
		assert(prog >= 0 && prog < kNumInternalVoices);

		return &mVoiceMem[(unsigned int)prog];
	} /*

	void GetVoiceCommon(int prog)->SetVoiceMode(EVoiceMode mode);
	void GetVoiceCommon(int prog)->SetLevel(EVoiceElement elem, int level);
	void GetVoiceCommon(int prog)->SetDetune(EVoiceElement elem, int detune);
	void GetVoiceCommon(int prog)->SetPortamentoTime(int time);
	void GetVoiceCommon(int prog)->SetModLFOPitchDepth(int depth);
	void GetVoiceCommon(int prog)->SetAftertouchLFOPitchDepth(int depth);
	void GetVoiceCommon(int prog)->SetPitchRateScale(EVoiceElement elem, EPitchRateScale scale);
	void GetVoiceCommon(int prog)->SetPitchRateScaleCenter(EVoiceElement elem, int note);
	void GetVoiceCommon(int prog)->SetNoteShift(EVoiceElement elem, int shift);
	void GetVoiceCommon(int prog)->SetName(const char* name); */

	VoiceElement* GetVoiceElement(const int prog, const EVoiceElement elem)
	{
		return GetVoiceCommon(prog)->GetElement(elem);
	} /*

	void GetVoiceElement(int prog, EVoiceElement elem)->SetWaveNo(int waveNo);
	void GetVoiceElement(int prog, EVoiceElement elem)->SetEGAttackRate(int rate);
	void GetVoiceElement(int prog, EVoiceElement elem)->SetEGReleaseRate(int rate);
	void GetVoiceElement(int prog, EVoiceElement elem)->SetLevelScaleBreakPoint(int idx, int note);
	void GetVoiceElement(int prog, EVoiceElement elem)->SetLevelScaleOffset(int idx, int ofs);
	void GetVoiceElement(int prog, EVoiceElement elem)->SetPan(int pan);
	void GetVoiceElement(int prog, EVoiceElement elem)->SetLFOSpeed(int speed);
	void GetVoiceElement(int prog, EVoiceElement elem)->SetLFODelay(int delay);
	void GetVoiceElement(int prog, EVoiceElement elem)->SetLFOPitchModDepth(int depth);
	void GetVoiceElement(int prog, EVoiceElement elem)->SetLFOAmpModDepth(int depth);
	void GetVoiceElement(int prog, EVoiceElement elem)->SetPitchLFOWave(EPitchLFOWave wave);
	void GetVoiceElement(int prog, EVoiceElement elem)->SetPitchEGRange(EPitchEGRange oct);
	void GetVoiceElement(int prog, EVoiceElement elem)->SetPitchEGVelocitySwitch(bool disable);
	void GetVoiceElement(int prog, EVoiceElement elem)->SetPitchEGRateScale(int scale);
	void GetVoiceElement(int prog, EVoiceElement elem)->SetPitchEGRate(EPitchEGRate idx, int rate);
	void GetVoiceElement(int prog, EVoiceElement elem)->SetPitchEGLevel(EPitchEGLevel idx, int level);
	void GetVoiceElement(int prog, EVoiceElement elem)->SetVelocityCurve(int curve); */

	// Returns first part number that is set to MIDI channel, or -1 if none.
	inline int GetPartNo(const int midiCh) const
	{
		assert(GetStatus() == true);
		assert(midiCh >= 0 && midiCh < kNumMidiChannels);

		return (signed char)mPartList[(unsigned int)midiCh][0];
	}

	static int GetMidiChannel(const int partNo)
	{
		assert(partNo >= 0 && partNo < kNumParts);
		return mMidiChannelTbl[(unsigned int)partNo];
	}

	// Returns pointer to 16 bytes, where first byte is EParamChange, and
	// other bytes vary.
	inline unsigned char* GetParamChange() { return mParamChange; }

	// Returns state size on success, or 0 on failure.
	int SerializeState(void* buf, int bufSize);
	int UnserializeState(const void* buf, int bufSize, bool paramChange = false);

	static inline int GetStateSize() { return kStateSize; }

private:
	static const int kMaxNumPoly = 28;
	static const int kMaxNumMono = 8;

	static const int kNumInternalVoices = 64;
	static const int kNumAltGroupTables = 5;

	template <class T> struct IntOsc
	{
		void Init();
		void Reset();
		void SetPeriod(double period);
		bool IncPhase();

		T mPhase, mPeriod;
	};

	enum EPartNoFlags
	{
		kFlagLegato = 64,
		kFlagHold1 = 128
	};

	enum EPEGState
	{
		kPEGStateAttack = 0,
		kPEGStateDecay1,
		kPEGStateDecay2,
		kPEGStateSustain,
		kPEGStateRelease,
		kPEGStateReleased
	};

	enum ELFOFlags
	{
		kFlagLFODelay = 128
	};

	struct WaveData
	{
		int GetPartNo(int flags = 0) const;
		const VoiceElement* GetElement() const;
	
		unsigned char mPartNo, mNote, mVelocity, mElem;
		unsigned short mAltGroup, mWaveTblIdx;

		union
		{
			const VoiceCommon* mVoice;
			const DrumSound* mDrumSound;
		};

		unsigned char mPEGState, mPEGRate;
		short mPEGLevel, mPEGTarget;
		unsigned char mPEGRateScale;

		unsigned char mEGRate;

		IntOsc<unsigned short> mPitchLFO;
		unsigned char mLFOFlags, mRand;
		IntOsc<unsigned short> mLFODelay;
		unsigned char mVibratoDepth;

		unsigned char mPortaCount;
		signed char mPortaPitch;

		short mPitch, mDetune, mPitchBend, mCAFPitch, mPitchMod;
		unsigned char mElemLevel, mVeloLevel, mTotalLevel, mPan, mReverb;
	};

	enum EPartDataFlags
	{
		kFlagVelocity = 32,
		kFlagPortamento = 64/*,
		kFlagHold1 = 128 */
	};

	struct PartData
	{
		unsigned char mFlags, mModWheel, mAftertouch, mPortaTime;

		signed char mPan;
		unsigned char mExpression;

		short mPitchBend;

		union
		{
			const VoiceCommon* mVoice;
			const DrumKit* mDrumKit;
		};

		unsigned char mRegParamMSB, mRegParamLSB;
		unsigned char mFineTuneMSB, mFineTuneLSB;

		unsigned char mPortaNote, mVoiceIdx;
		unsigned char mVoiceBank[2];
	};

	struct MonoData
	{
		unsigned char mNumNotes, mVoiceIdx, mNote, mVelocity;

		signed char mAlloc[2];
		unsigned char mNoteList[kMaxNumMono];
	};

	enum ESysExState
	{
		kSysExStatus = 0,     // F0

		// General MIDI Mode On
		kSysExMfrID,          // 7E
		kSysExNonRealTime,    // xn
		kSysExGeneralMidi,    // 09
		kSysExGMModeOn,       // 01

		/* MIDI Master Volume
		kSysExMfrID, */       // 7F
		kSysExRealTime,       // xn
		kSysExDeviceControl,  // 04
		kSysExMasterVolume,   // 01
		kSysExVolumeLSB,      // ll
		kSysExVolumeMSB,      // mm

		/* Parameter change
		kSysExMfrID, */       // 43
		kSysExParamChange,    // 1n
		kSysExModelID,        // 27
		kSysExAddrHigh,       // aa
		kSysExAddrMid,        // aa
		kSysExAddrLow,        // aa
		kSysExData,           // dd ... cc
		kSysExAllParamsReset, // F7

		/* Disk Music On
		kSysExMfrID,          // 43
		kSysExParamChange, */ // 73
		kSysExClaviModelID,   // 01
		kSysExDiskMusicOn,    // 14

		// Checksum error
		kSysExIllegalData = 0x80
	};

	template <class T> void ProcessAudio(T* outL, T* outR, int nFrames);

	void ResetTimers();

	void ProcessPitchMod();
	bool ProcessPitchEG(WaveData* waveData);

	int ApplyPitchEGRateScale(int rate, int velocity, int rateScale) const;
	static int ApplyPitchEGRange(int level, int velocity, int range);

	bool ProcessPitchLFO(WaveData* waveData);
	bool ProcessPortamento(WaveData* waveData);

	void UpdatePitchMod(WaveGen* waveGen, WaveData* waveData);
	void UpdatePitch(WaveGen* waveGen, const WaveData* waveData);

	void ProcessNoteOnCounters();

	void LoadWave(WaveGen* waveGen, const WaveData* waveData);
	void KeyOn(WaveGen* waveGen, WaveData* waveData);

	void AttackPitchEG(WaveData* waveData, int note, int velocity, const VoiceElement* element);
	static int ScaleLFODelay(int delay);

	void ProcessReverbState();
	void SetReverbTime(int type, int time);

	void ProcessNoteOffCounters();

	void PolyNoteOff(int partNo, int note);
	void MonoNoteOff(int partNo, int note);

	int ElementNoteOff(int alloc);

	void ReleasePitchEG(WaveData* waveData, int velocity, const VoiceElement* element);
	static int ApplyVelocitySense(int velocity, int sense);

	void PolyNoteOn(int partNo, int note, int velocity);
	void MonoNoteOn(int partNo, int note, int velocity);

	int ElementNoteOn(int partNo, int note, int velocity, int elem, int skip = -1, int reuse = -1);

	static int ApplyPitchRateScale(int rateScale, int center, int note, int* pFine);
	const SampleSet* FindSampleSet(int wave, int note) const;

	int AllocVoice(int skip = -1) const;
	void FastRelease(WaveGen* waveGen);

	static int ApplyLevelScale(const VoiceElement* element, int note);

	void DrumNoteOn(int note, int velocity);
	int AllocDrumVoice(int altGroup);

	void UpdatePitchModDepth(int partNo);

	void UpdateTotalLevel(int partNo, int expr, int vol);
	int GetTotalLevel(int level, int velo, int expr, int vol) const;

	int Hold1NotesOff(int partNo);

	static int GetDetune(int msb, int lsb);
	void UpdateDetune(int partNo, int detune);

	void PartSoundOff(int partNo);

	const char* LoadProgram(int partNo, int prog, unsigned char* pBank);

	bool IsActivePart(int partNo) const;
	void LoadDrumKit(int drumKitIdx, const DrumKit* drumKit);

	static int GetAftertouchPitch(int caf, int control);
	static int GetPitchBend(int pitchBend, int range);

	int ParseSysExByte(int state, int byte);

	void ResetWaveData();
	void ResetPartData(bool paramChange = false);
	void ResetMultiPart();
	void ResetVoiceMemory();

	void LoadDefaultPrograms(bool paramChange = false);

	int ParseSysExData(int state, int addr, int data);
	void ParseSystemData(int addr, int data);
	void ParseMultiPartData(int addr, int partNo, int data);

	void UpdatePartList();

	void ParseDrumSetupData(int addr, int note, int data);

	void ParseVoiceMemoryData(int addr, int prog, int data);
	void ParseVoiceCommonData(int addr, int prog, int data);
	void ParseVoiceElementData(int addr, int prog, EVoiceElement elem, int data);

	void SetParamChange(EParamChange param, int data);

	double WDL_FIXALIGN mSamplePeriod;

	WaveGen mWaveGen[kMaxNumPoly];
	Reverb mReverb;

	IntOsc<unsigned int> mPitchModTimer;
	IntOsc<unsigned int> mNoteOnTimer;
	IntOsc<unsigned int> mReverbStateTimer;
	IntOsc<unsigned int> mNoteOffTimer;

	int mPitchModIdx;

	unsigned char mNoteOnCounter[kMaxNumPoly];

	enum EReverbState
	{
		kReverbStateInit = 0,
		kReverbStateIdle = 1,
		kReverbStateLoad = 6,
		kReverbStateUnmute = 37
	};

	unsigned char mReverbState;
	unsigned char mReverbType, mReverbTime, mReverbOutputLevel;

	int mNumNoteOffCounters;
	unsigned char mNoteOffCounter[kMaxNumPoly];

	WaveData mWaveData[kMaxNumPoly];
	PartData mPartData[kNumParts];
	MonoData mMonoData[kNumParts];

	unsigned char mPartList[kNumMidiChannels][kNumParts + 1];
	unsigned char mAllocList[kMaxNumPoly];

	Firmware mFirmware;
	WaveTbl mWaveTbl;

	System mSystem;
	MultiCommon mMultiCommon;
	MultiPart mMultiPart[kNumParts];
	VoiceCommon mVoiceMem[kNumInternalVoices];
	DrumSetup mDrumSetup[kNumDrumNotes];

	short mAltGroup[kNumDrumNotes];

	unsigned char mSysExState, mSysExData[2], mSysExChecksum;
	int mSysExAddr;

	unsigned char mParamChange[16];

	static const unsigned char mPartNoTbl[kNumParts];
	static const unsigned char mMidiChannelTbl[kNumParts];
	static const unsigned char mPitchModScheduleTbl[kMaxNumPoly][2];
	static const unsigned short mPitchLFOSpeedTbl[8];
	static const unsigned char mAltGroupTbl[kNumAltGroupTables][kNumDrumNotes];
	static const unsigned char mReverbTimeOffsetTbl[3][4];
	static const int kStateSize;
}
WDL_FIXALIGN;

} // namespace TG101
