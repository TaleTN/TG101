// Copyright (C) 2022-2025 Theo Niessink <theo@taletn.com>
// This work is free. You can redistribute it and/or modify it under the
// terms of the Do What The Fuck You Want To Public License, Version 2,
// as published by Sam Hocevar. See http://www.wtfpl.net/ for more details.

#include "System.h"

namespace TG101 {

void System::Init()
{
	Reset();

	SetDeviceNo(kDeviceNoAll);
	SetSoundModuleMode(kModeGeneralMidi);
	SetVelocityMeter(kVelocityMeterAuto);
}

void System::Reset()
{
	SetMasterTune(128);
	SetTranspose(64);

	SetEnable(kEnableSysEx, true);
	SetEnable(kEnableProgramChange, true);
	SetEnable(kEnableControlChange, true);

	SetMasterVolume(127);
}

void MultiCommon::Init()
{
	Reset();
	mBuf[3] = mBuf[4] = mBuf[5] = 0;
}

void MultiCommon::Reset()
{
	SetReverbType(kReverbHall1);
	SetReverbTime(33); // GetReverbTime(kReverbHall1)
	SetReverbOutputLevel(62); // GetReverbOutputLevel(kReverbHall1)
}

int MultiCommon::GetReverbTime(const EReverbType type)
{
	assert(type >= 0 && type < kNumReverbTypes);

	static const unsigned char tbl[kNumReverbTypes] =
	{
		33, // kReverbHall1
		41, // kReverbHall2
		20, // kReverbRoom1
		14, // kReverbRoom2
		7,  // kReverbPlate1
		15, // kReverbPlate2
		40, // kReverbDelay1
		35  // kReverbDelay2
	};

	return tbl[(unsigned int)type];
}

int MultiCommon::GetReverbOutputLevel(const EReverbType type)
{
	assert(type >= 0 && type < kNumReverbTypes);

	static const unsigned char tbl[kNumReverbTypes] =
	{
		62, // kReverbHall1
		65, // kReverbHall2
		66, // kReverbRoom1
		67, // kReverbRoom2
		68, // kReverbPlate1
		60, // kReverbPlate2
		65, // kReverbDelay1
		63  // kReverbDelay2
	};

	return tbl[(unsigned int)type];
}

} // namespace TG101
