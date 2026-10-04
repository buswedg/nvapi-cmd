#define _CRT_SECURE_NO_WARNINGS
#define _CRT_NONSTDC_NO_WARNINGS

#include <Windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAKE_NVAPI_VERSION(type, version) ((unsigned int)(sizeof(type) | ((version) << 16)))

struct NV_GPU_PERF_PSTATES20_PARAM_DELTA
{
	int value;

	struct
	{
		int min;
		int max;
	} valueRange;
};

struct NV_GPU_PSTATE20_BASE_VOLTAGE_ENTRY
{
	unsigned int domainId;
	unsigned int editable : 1;
	unsigned int reserved : 31;
	unsigned int voltageUV;
	NV_GPU_PERF_PSTATES20_PARAM_DELTA voltageDeltaUV;
};

struct NV_GPU_PSTATE20_CLOCK_ENTRY
{
	unsigned int domainId;
	unsigned int typeId;
	unsigned int editable : 1;
	unsigned int reserved : 31;
	NV_GPU_PERF_PSTATES20_PARAM_DELTA frequencyDeltaKHz;

	union
	{
		struct
		{
			unsigned int frequencyKHz;
		} single;

		struct
		{
			unsigned int minFrequencyKHz;
			unsigned int maxFrequencyKHz;
			unsigned int domainId;
			unsigned int minVoltageUV;
			unsigned int maxVoltageUV;
		} range;
	} data;
};

struct NV_GPU_PERF_PSTATES20_INFO
{
	unsigned int version;
	unsigned int editable : 1;
	unsigned int reserved : 31;
	unsigned int numPStates;
	unsigned int numClocks;
	unsigned int numBaseVoltages;

	struct
	{
		unsigned int pStateId;
		unsigned int editable : 1;
		unsigned int reserved : 31;
		NV_GPU_PSTATE20_CLOCK_ENTRY clocks[8];
		NV_GPU_PSTATE20_BASE_VOLTAGE_ENTRY baseVoltages[4];
	} pStates[16];

	struct
	{
		unsigned int numVoltages;
		NV_GPU_PSTATE20_BASE_VOLTAGE_ENTRY voltages[4];
	} overVoltage;
};

struct NV_GPU_CLOCK_LOCK
{
	unsigned int version;
	unsigned int flags;
	unsigned int count;

	struct
	{
		unsigned int index;
		unsigned int unknown1;
		unsigned int mode;
		unsigned int unknown2;
		unsigned int voltageUV;
		unsigned int unknown3;
	} entries[32];
};

struct NV_GPU_POWER_STATUS
{
	unsigned int version;
	unsigned int count;

	struct
	{
		unsigned int unknown1;
		unsigned int unknown2;
		unsigned int power;
		unsigned int unknown3;
	} entries[4];
};

struct NV_GPU_THERMAL_LIMIT
{
	unsigned int version;
	unsigned int count;

	struct
	{
		unsigned int controller;
		unsigned int value;
		unsigned int flags;
	} entries[4];
};

struct NV_GPU_COOLER_LEVEL
{
	unsigned int version;

	struct
	{
		unsigned int level;
		unsigned int policy;
	} coolers[3];
};

struct NV_GPU_FAN_COOLERS_CONTROL
{
	unsigned int version;
	unsigned int unknown1;
	unsigned int count;
	unsigned int unknown2[8];

	struct
	{
		unsigned int index;
		unsigned int level;
		unsigned int mode;
		unsigned int unknown3[8];
	} coolers[32];
};

struct NV_GPU_SET_ILLUMINATION_PARM
{
	unsigned int version;
	void* gpuHandle;
	unsigned int attribute;
	unsigned int value;
};

struct NV_GPU_CLOCK_MASKS
{
	unsigned int version;
	unsigned char mask[32];
	unsigned char unknown1[32];

	struct
	{
		unsigned int clockType;
		unsigned char enabled;
		unsigned char unknown2[19];
	} clocks[255];
};

struct NV_GPU_VFP_CURVE
{
	unsigned int version;
	unsigned char mask[32];
	unsigned char unknown1[32];

	struct
	{
		unsigned int clockType;
		unsigned int frequencyKHz;
		unsigned int voltageUV;
		unsigned char unknown2[16];
	} clocks[255];
};

struct NV_GPU_CLOCK_TABLE
{
	unsigned int version;
	unsigned char mask[32];
	unsigned char unknown1[32];

	struct
	{
		unsigned int clockType;
		unsigned char unknown2[16];
		int frequencyDeltaKHz;
		unsigned char unknown3[12];
	} clocks[255];
};

struct AdapterInfo
{
	int size;
	int adapterIndex;
	char strUDID[256];
	int busNumber;
	int deviceNumber;
	int functionNumber;
	int vendorID;
	char adapterName[256];
	char displayName[256];
	int present;
	int exist;
	char driverPath[256];
	char driverPathExt[256];
	char pnpString[256];
	int osDisplayIndex;
};

void* (__cdecl* NvAPI_QueryInterface)(unsigned int offset) = 0;
int(__cdecl* NvAPI_Initialize)() = 0;
int(__cdecl* NvAPI_Unload)() = 0;
int(__cdecl* NvAPI_RestartDisplayDriver)() = 0;
int(__cdecl* NvAPI_EnumPhysicalGPUs)(void** gpuHandles, unsigned int* gpuCount) = 0;
int(__cdecl* NvAPI_GPU_SetPstates20)(void* gpuHandle, NV_GPU_PERF_PSTATES20_INFO* pStatesInfo) = 0;
int(__cdecl* NvAPI_GPU_GetClockBoostLock)(void* gpuHandle, NV_GPU_CLOCK_LOCK* clockLock) = 0;
int(__cdecl* NvAPI_GPU_SetClockBoostLock)(void* gpuHandle, NV_GPU_CLOCK_LOCK* clockLock) = 0;
int(__cdecl* NvAPI_GPU_ClientPowerPoliciesSetStatus)(void* gpuHandle, NV_GPU_POWER_STATUS* powerStatus) = 0;
int(__cdecl* NvAPI_GPU_ClientThermalPoliciesSetLimit)(void* gpuHandle, NV_GPU_THERMAL_LIMIT* thermalLimit) = 0;
int(__cdecl* NvAPI_GPU_SetCoolerLevels)(void* gpuHandle, unsigned int coolerIndex, NV_GPU_COOLER_LEVEL* coolerLevel) = 0;
int(__cdecl* NvAPI_GPU_ClientFanCoolersGetControl)(void* gpuHandle, NV_GPU_FAN_COOLERS_CONTROL* coolersControl) = 0;
int(__cdecl* NvAPI_GPU_ClientFanCoolersSetControl)(void* gpuHandle, NV_GPU_FAN_COOLERS_CONTROL* coolersControl) = 0;
int(__cdecl* NvAPI_GPU_SetIllumination)(NV_GPU_SET_ILLUMINATION_PARM* illuminationInfo) = 0;
int(__cdecl* NvAPI_GPU_SetPstate)(void* gpuHandle, unsigned int pState, unsigned int setType) = 0;
int(__cdecl* NvAPI_GPU_SetPstateClientLimits)(void* gpuHandle, unsigned int limitType, unsigned int pState) = 0;
int(__cdecl* NvAPI_GPU_EnableDynamicPstates)(void* gpuHandle, unsigned int dynamicPStates) = 0;
int(__cdecl* NvAPI_GPU_EnableOverclockedPstates)(void* gpuHandle, unsigned int overclockedPstates) = 0;
int(__cdecl* NvAPI_GPU_GetBusId)(void* gpuHandle, unsigned int* busId) = 0;
int(__cdecl* NvAPI_GPU_GetClockBoostMask)(void* gpuHandle, NV_GPU_CLOCK_MASKS* clockMasks) = 0;
int(__cdecl* NvAPI_GPU_GetVFPCurve)(void* gpuHandle, NV_GPU_VFP_CURVE* vfpCurve) = 0;
int(__cdecl* NvAPI_GPU_GetClockBoostTable)(void* gpuHandle, NV_GPU_CLOCK_TABLE* clockTable) = 0;
int(__cdecl* NvAPI_GPU_SetClockBoostTable)(void* gpuHandle, NV_GPU_CLOCK_TABLE* clockTable) = 0;

enum class LedType
{
	Logo = 0,
	SliBridge = 1
};

enum class PStateLimitType
{
	Soft = 1,
	Hard = 2,
	All = 3
};

bool NvApi = true;
bool LogFileEnable = true;

void* NvApiGpuHandles[128] = { 0 };

#define LOG(expression) Log(#expression, strrchr(__FILE__, '\\') + 1, __LINE__, (intptr_t) (expression))

FILE* LogFile = 0;

intptr_t Log(const char* expression, const char* fileName, unsigned int line, intptr_t result)
{
	if (LogFile)
	{
		time_t t = time(0);
		tm* local = localtime(&t);

		fprintf(LogFile, "[%02d.%02d.%04d %02d:%02d:%02d][%8s:%04d] %-102s %-20zd (0x%0*zX)\n",
			local->tm_mday, local->tm_mon + 1, local->tm_year + 1900, local->tm_hour, local->tm_min, local->tm_sec, fileName, line, expression, result, (unsigned int)sizeof(result) * 2, result);

		fflush(LogFile);
	}

	return result;
}

int NvApiLoad()
{
	int result = -1;

	HMODULE nvapi = 0;

#if defined _WIN64
	char nvapiDllName[] = "nvapi64.dll";
#else
	char nvapiDllName[] = "nvapi.dll";
#endif

	LOG(nvapi = LoadLibraryA(nvapiDllName));

	result = !(nvapi != 0);

	if (result == 0)
	{
		LOG(NvAPI_QueryInterface = (void* (__cdecl*)(unsigned int)) GetProcAddress(nvapi, "nvapi_QueryInterface"));

		result = !(NvAPI_QueryInterface != 0);

		if (result == 0)
		{
			NvAPI_Initialize = (int(__cdecl*)()) NvAPI_QueryInterface(0x0150E828);
			NvAPI_Unload = (int(__cdecl*)()) NvAPI_QueryInterface(0xD22BDD7E);
			NvAPI_RestartDisplayDriver = (int(__cdecl*)()) NvAPI_QueryInterface(0xB4B26B65);
			NvAPI_EnumPhysicalGPUs = (int(__cdecl*)(void**, unsigned int*)) NvAPI_QueryInterface(0xE5AC921F);
			NvAPI_GPU_SetPstates20 = (int(__cdecl*)(void*, NV_GPU_PERF_PSTATES20_INFO*)) NvAPI_QueryInterface(0x0F4DAE6B);
			NvAPI_GPU_GetClockBoostLock = (int(__cdecl*)(void*, NV_GPU_CLOCK_LOCK*)) NvAPI_QueryInterface(0xE440B867);
			NvAPI_GPU_SetClockBoostLock = (int(__cdecl*)(void*, NV_GPU_CLOCK_LOCK*)) NvAPI_QueryInterface(0x39442CFB);
			NvAPI_GPU_ClientPowerPoliciesSetStatus = (int(__cdecl*)(void*, NV_GPU_POWER_STATUS*)) NvAPI_QueryInterface(0xAD95F5ED);
			NvAPI_GPU_ClientThermalPoliciesSetLimit = (int(__cdecl*)(void*, NV_GPU_THERMAL_LIMIT*)) NvAPI_QueryInterface(0x34C0B13D);
			NvAPI_GPU_SetCoolerLevels = (int(__cdecl*)(void*, unsigned int, NV_GPU_COOLER_LEVEL*)) NvAPI_QueryInterface(0x891FA0AE);
			NvAPI_GPU_ClientFanCoolersGetControl = (int(__cdecl*)(void*, NV_GPU_FAN_COOLERS_CONTROL*)) NvAPI_QueryInterface(0x814B209F);
			NvAPI_GPU_ClientFanCoolersSetControl = (int(__cdecl*)(void*, NV_GPU_FAN_COOLERS_CONTROL*)) NvAPI_QueryInterface(0xA58971A5);
			NvAPI_GPU_SetIllumination = (int(__cdecl*)(NV_GPU_SET_ILLUMINATION_PARM*)) NvAPI_QueryInterface(0x0254A187);
			NvAPI_GPU_SetPstate = (int(__cdecl*)(void*, unsigned int, unsigned int)) NvAPI_QueryInterface(0x025BFB10);
			NvAPI_GPU_SetPstateClientLimits = (int(__cdecl*)(void*, unsigned int, unsigned int)) NvAPI_QueryInterface(0xFDFC7D49);
			NvAPI_GPU_EnableDynamicPstates = (int(__cdecl*)(void*, unsigned int)) NvAPI_QueryInterface(0xFA579A0F);
			NvAPI_GPU_EnableOverclockedPstates = (int(__cdecl*)(void*, unsigned int)) NvAPI_QueryInterface(0xB23B70EE);
			NvAPI_GPU_GetBusId = (int(__cdecl*)(void*, unsigned int*)) NvAPI_QueryInterface(0x1BE0B8E5);
			NvAPI_GPU_GetClockBoostMask = (int(__cdecl*)(void*, NV_GPU_CLOCK_MASKS*)) NvAPI_QueryInterface(0x507B4B59);
			NvAPI_GPU_GetVFPCurve = (int(__cdecl*)(void*, NV_GPU_VFP_CURVE*)) NvAPI_QueryInterface(0x21537AD4);
			NvAPI_GPU_GetClockBoostTable = (int(__cdecl*)(void*, NV_GPU_CLOCK_TABLE*)) NvAPI_QueryInterface(0x23F1B133);
			NvAPI_GPU_SetClockBoostTable = (int(__cdecl*)(void*, NV_GPU_CLOCK_TABLE*)) NvAPI_QueryInterface(0x0733E009);
		}
	}

	return result;
}

int NvApiInit()
{
	int result = -1;

	if (NvAPI_Initialize)
	{
		LOG(result = NvAPI_Initialize());
	}

	return result;
}

int NvApiFree()
{
	int result = -1;

	if (NvAPI_Unload)
	{
		LOG(result = NvAPI_Unload());
	}

	return result;
}

int NvApiRestartDriver()
{
	int result = -1;

	if (NvAPI_RestartDisplayDriver)
	{
		LOG(result = NvAPI_RestartDisplayDriver());
	}

	return result;
}

int NvApiEnumGpus()
{
	int result = -1;

	if ((NvAPI_EnumPhysicalGPUs) && (NvAPI_GPU_GetBusId))
	{
		void* handles[64] = { 0 };
		unsigned int count = 0;

		LOG(result = NvAPI_EnumPhysicalGPUs(handles, &count));

		if (result == 0)
		{
			for (unsigned int i = 0; i < count; ++i)
			{
				unsigned int busId = 0;
				int busIdResult = 0;

				LOG(busIdResult = NvAPI_GPU_GetBusId(handles[i], &busId));

				if (busIdResult == 0)
					LOG(NvApiGpuHandles[busId] = handles[i]);
			}
		}
	}

	return result;
}

int NvApiSetCoreClockOffset(unsigned int gpuBusId, unsigned int pState, int frequencyOffsetKHz)
{
	int result = -1;

	if (NvAPI_GPU_SetPstates20)
	{
		NV_GPU_PERF_PSTATES20_INFO pStatesInfo = { 0 };

		pStatesInfo.version = MAKE_NVAPI_VERSION(pStatesInfo, 2);
		pStatesInfo.numPStates = 1;
		pStatesInfo.numClocks = 1;
		pStatesInfo.pStates[0].pStateId = pState;
		pStatesInfo.pStates[0].clocks[0].domainId = 0;
		pStatesInfo.pStates[0].clocks[0].typeId = 0;
		pStatesInfo.pStates[0].clocks[0].frequencyDeltaKHz.value = frequencyOffsetKHz;

		LOG(result = NvAPI_GPU_SetPstates20(NvApiGpuHandles[gpuBusId], &pStatesInfo));
	}

	return result;
}

int NvApiSetMemoryClockOffset(unsigned int gpuBusId, unsigned int pState, int frequencyOffsetKHz)
{
	int result = -1;

	if (NvAPI_GPU_SetPstates20)
	{
		NV_GPU_PERF_PSTATES20_INFO pStatesInfo = { 0 };

		pStatesInfo.version = MAKE_NVAPI_VERSION(pStatesInfo, 2);
		pStatesInfo.numPStates = 1;
		pStatesInfo.numClocks = 1;
		pStatesInfo.pStates[0].pStateId = pState;
		pStatesInfo.pStates[0].clocks[0].domainId = 4;
		pStatesInfo.pStates[0].clocks[0].typeId = 0;
		pStatesInfo.pStates[0].clocks[0].frequencyDeltaKHz.value = frequencyOffsetKHz;

		LOG(result = NvAPI_GPU_SetPstates20(NvApiGpuHandles[gpuBusId], &pStatesInfo));
	}

	return result;
}

int NvApiSetVoltageOffset(unsigned int gpuBusId, unsigned int pState, int voltageOffsetUV)
{
	int result = -1;

	if (NvAPI_GPU_SetPstates20)
	{
		NV_GPU_PERF_PSTATES20_INFO pStatesInfo = { 0 };

		pStatesInfo.version = MAKE_NVAPI_VERSION(pStatesInfo, 2);
		pStatesInfo.numPStates = 1;
		pStatesInfo.numBaseVoltages = 1;
		pStatesInfo.pStates[0].pStateId = pState;
		pStatesInfo.pStates[0].baseVoltages[0].domainId = 0;
		pStatesInfo.pStates[0].baseVoltages[0].voltageDeltaUV.value = voltageOffsetUV;

		LOG(result = NvAPI_GPU_SetPstates20(NvApiGpuHandles[gpuBusId], &pStatesInfo));
	}

	return result;
}

int NvApiSetOverVoltageOffset(unsigned int gpuBusId, int voltageOffsetUV)
{
	int result = -1;

	if (NvAPI_GPU_SetPstates20)
	{
		NV_GPU_PERF_PSTATES20_INFO pStatesInfo = { 0 };

		pStatesInfo.version = MAKE_NVAPI_VERSION(pStatesInfo, 2);
		pStatesInfo.overVoltage.numVoltages = 1;
		pStatesInfo.overVoltage.voltages[0].domainId = 0;
		pStatesInfo.overVoltage.voltages[0].voltageDeltaUV.value = voltageOffsetUV;

		LOG(result = NvAPI_GPU_SetPstates20(NvApiGpuHandles[gpuBusId], &pStatesInfo));
	}

	return result;
}

int NvApiSetVoltageLock(unsigned int gpuBusId, unsigned int voltageUV)
{
	int result = -1;

	if ((NvAPI_GPU_GetClockBoostLock) && (NvAPI_GPU_SetClockBoostLock))
	{
		NV_GPU_CLOCK_LOCK clockLock = { 0 };

		clockLock.version = MAKE_NVAPI_VERSION(clockLock, 1);

		LOG(result = NvAPI_GPU_GetClockBoostLock(NvApiGpuHandles[gpuBusId], &clockLock));

		if (result == 0)
		{
			for (unsigned int i = 0; i < clockLock.count; ++i)
			{
				if (clockLock.entries[i].index == 6)
				{
					clockLock.entries[i].mode = (voltageUV != 0) ? 3 : 0;
					clockLock.entries[i].voltageUV = voltageUV;
					clockLock.entries[i].unknown3 = 0;
				}
			}

			LOG(result = NvAPI_GPU_SetClockBoostLock(NvApiGpuHandles[gpuBusId], &clockLock));
		}
	}

	return result;
}

int NvApiSetPowerLimit(unsigned int gpuBusId, unsigned int power)
{
	int result = -1;

	if (NvAPI_GPU_ClientPowerPoliciesSetStatus)
	{
		NV_GPU_POWER_STATUS powerStatus = { 0 };

		powerStatus.version = MAKE_NVAPI_VERSION(powerStatus, 1);
		powerStatus.count = 1;
		powerStatus.entries[0].unknown1 = 0;
		powerStatus.entries[0].power = power * 1000;

		LOG(result = NvAPI_GPU_ClientPowerPoliciesSetStatus(NvApiGpuHandles[gpuBusId], &powerStatus));
	}

	return result;
}

int NvApiSetTempLimit(unsigned int gpuBusId, bool priority, unsigned int tempC)
{
	int result = -1;

	if (NvAPI_GPU_ClientThermalPoliciesSetLimit)
	{
		NV_GPU_THERMAL_LIMIT thermalLimit = { 0 };

		thermalLimit.version = MAKE_NVAPI_VERSION(thermalLimit, 2);
		thermalLimit.count = 1;
		thermalLimit.entries[0].controller = 1;
		thermalLimit.entries[0].value = tempC << 8;
		thermalLimit.entries[0].flags = priority ? 1 : 0;

		LOG(result = NvAPI_GPU_ClientThermalPoliciesSetLimit(NvApiGpuHandles[gpuBusId], &thermalLimit));
	}

	return result;
}

int NvApiSetFanSpeed(unsigned int gpuBusId, unsigned int fanIndex, bool defaultMode, unsigned int speed)
{
	int result = -1;

	if (NvAPI_GPU_SetCoolerLevels)
	{
		NV_GPU_COOLER_LEVEL coolerLevel = { 0 };

		coolerLevel.version = MAKE_NVAPI_VERSION(coolerLevel, 1);
		coolerLevel.coolers[0].level = speed;
		coolerLevel.coolers[0].policy = defaultMode ? 32 : 1;

		LOG(result = NvAPI_GPU_SetCoolerLevels(NvApiGpuHandles[gpuBusId], fanIndex, &coolerLevel));
	}

	return result;
}

int NvApiSetFanSpeed2(unsigned int gpuBusId, unsigned int fanIndex, bool defaultMode, unsigned int speed)
{
	int result = -1;

	if (NvAPI_GPU_ClientFanCoolersSetControl)
	{
		NV_GPU_FAN_COOLERS_CONTROL coolersControl = { 0 };

		coolersControl.version = MAKE_NVAPI_VERSION(coolersControl, 1);

		if (fanIndex == 0)
		{
			if (NvAPI_GPU_ClientFanCoolersGetControl)
			{
				LOG(result = NvAPI_GPU_ClientFanCoolersGetControl(NvApiGpuHandles[gpuBusId], &coolersControl));

				if (result == 0)
				{
					for (unsigned int i = 0; i < coolersControl.count; ++i)
					{
						coolersControl.coolers[i].level = speed;
						coolersControl.coolers[i].mode = defaultMode ? 0 : 1;
					}
				}
				else
				{
					return result;
				}
			}
		}
		else
		{
			coolersControl.count = 1;

			coolersControl.coolers[0].index = fanIndex;
			coolersControl.coolers[0].level = speed;
			coolersControl.coolers[0].mode = defaultMode ? 0 : 1;
		}

		LOG(result = NvAPI_GPU_ClientFanCoolersSetControl(NvApiGpuHandles[gpuBusId], &coolersControl));
	}

	return result;
}

int NvApiSetLedBrightness(unsigned int gpuBusId, LedType ledType, unsigned int brightness)
{
	int result = -1;

	if (NvAPI_GPU_SetIllumination)
	{
		NV_GPU_SET_ILLUMINATION_PARM illuminationInfo = { 0 };

		illuminationInfo.version = MAKE_NVAPI_VERSION(illuminationInfo, 1);
		illuminationInfo.gpuHandle = NvApiGpuHandles[gpuBusId];
		illuminationInfo.attribute = (unsigned int)ledType;
		illuminationInfo.value = brightness;

		LOG(result = NvAPI_GPU_SetIllumination(&illuminationInfo));
	}

	return result;
}

int NvApiSetPState(unsigned int gpuBusId, unsigned int pState)
{
	int result = -1;

	if (NvAPI_GPU_SetPstate)
	{
		LOG(result = NvAPI_GPU_SetPstate(NvApiGpuHandles[gpuBusId], pState, 2));
	}

	return result;
}

int NvApiSetPStateLimit(unsigned int gpuBusId, PStateLimitType limitType, unsigned int pState)
{
	int result = -1;

	if (NvAPI_GPU_SetPstateClientLimits)
	{
		LOG(result = NvAPI_GPU_SetPstateClientLimits(NvApiGpuHandles[gpuBusId], (unsigned int)limitType, pState));
	}

	return result;
}

int NvApiEnableDynamicPStates(unsigned int gpuBusId, bool enabled)
{
	int result = -1;

	if (NvAPI_GPU_EnableDynamicPstates)
	{
		LOG(result = NvAPI_GPU_EnableDynamicPstates(NvApiGpuHandles[gpuBusId], enabled ? 1 : 0));
	}

	return result;
}

int NvApiEnableOverclockedPStates(unsigned int gpuBusId, bool enabled)
{
	int result = -1;

	if (NvAPI_GPU_EnableOverclockedPstates)
	{
		LOG(result = NvAPI_GPU_EnableOverclockedPstates(NvApiGpuHandles[gpuBusId], enabled ? 1 : 0));
	}

	return result;
}

int NvApiGetCurve(unsigned int gpuBusId, unsigned int* count, unsigned int* voltageUV, unsigned int* frequencyKHz)
{
	int result = -1;

	if ((NvAPI_GPU_GetClockBoostMask) && (NvAPI_GPU_GetVFPCurve))
	{
		NV_GPU_CLOCK_MASKS clockMasks = { 0 };

		clockMasks.version = MAKE_NVAPI_VERSION(clockMasks, 1);

		LOG(result = NvAPI_GPU_GetClockBoostMask(NvApiGpuHandles[gpuBusId], &clockMasks));

		if (result == 0)
		{
			NV_GPU_VFP_CURVE vfpCurve = { 0 };

			vfpCurve.version = MAKE_NVAPI_VERSION(vfpCurve, 1);
			memcpy(vfpCurve.mask, clockMasks.mask, sizeof(vfpCurve.mask));

			LOG(result = NvAPI_GPU_GetVFPCurve(NvApiGpuHandles[gpuBusId], &vfpCurve));

			if (result == 0)
			{
				if (count)
					*count = 0;

				for (unsigned int i = 0; i < 255; ++i)
				{
					if ((clockMasks.clocks[i].enabled == 1) && (vfpCurve.clocks[i].clockType == 0))
					{
						if (count)
						{
							if (voltageUV)
								voltageUV[*count] = vfpCurve.clocks[i].voltageUV;

							if (frequencyKHz)
								frequencyKHz[*count] = vfpCurve.clocks[i].frequencyKHz;

							++(*count);
						}
					}
				}
			}
		}
	}

	return result;
}

int NvApiSetCurve(unsigned int gpuBusId, unsigned int count, unsigned int* voltageUV, int* frequencyDeltaKHz)
{
	int result = -1;

	if ((NvAPI_GPU_GetClockBoostMask) && (NvAPI_GPU_GetVFPCurve) && (NvAPI_GPU_GetClockBoostTable) && (NvAPI_GPU_SetClockBoostTable))
	{
		NV_GPU_CLOCK_MASKS clockMasks = { 0 };

		clockMasks.version = MAKE_NVAPI_VERSION(clockMasks, 1);

		LOG(result = NvAPI_GPU_GetClockBoostMask(NvApiGpuHandles[gpuBusId], &clockMasks));

		if (result == 0)
		{
			NV_GPU_CLOCK_TABLE clockTable = { 0 };

			clockTable.version = MAKE_NVAPI_VERSION(clockTable, 1);
			memcpy(clockTable.mask, clockMasks.mask, sizeof(clockTable.mask));

			if (count > 0)
			{
				NV_GPU_VFP_CURVE vfpCurve = { 0 };

				vfpCurve.version = MAKE_NVAPI_VERSION(vfpCurve, 1);
				memcpy(vfpCurve.mask, clockMasks.mask, sizeof(vfpCurve.mask));

				LOG(result = NvAPI_GPU_GetVFPCurve(NvApiGpuHandles[gpuBusId], &vfpCurve));

				if (result == 0)
				{
					LOG(result = NvAPI_GPU_GetClockBoostTable(NvApiGpuHandles[gpuBusId], &clockTable));

					if (result == 0)
					{
						for (unsigned int i = 0; i < 255; ++i)
						{
							if ((clockMasks.clocks[i].enabled == 1) && (vfpCurve.clocks[i].clockType == 0))
							{
								if (voltageUV)
								{
									for (unsigned int j = 0; j < count; ++j)
									{
										if (voltageUV[j] == vfpCurve.clocks[i].voltageUV)
										{
											if (frequencyDeltaKHz)
												clockTable.clocks[i].frequencyDeltaKHz = frequencyDeltaKHz[j];

											break;
										}
									}
								}
							}
						}

						LOG(result = NvAPI_GPU_SetClockBoostTable(NvApiGpuHandles[gpuBusId], &clockTable));
					}
				}
			}
			else
			{
				LOG(result = NvAPI_GPU_SetClockBoostTable(NvApiGpuHandles[gpuBusId], &clockTable));
			}
		}
	}

	return result;
}

int NvApiResetCurve(unsigned int gpuBusId)
{
	int result = -1;

	if ((NvAPI_GPU_GetClockBoostMask) && (NvAPI_GPU_GetVFPCurve) && (NvAPI_GPU_GetClockBoostTable) && (NvAPI_GPU_SetClockBoostTable))
	{
		NV_GPU_CLOCK_MASKS clockMasks = { 0 };

		clockMasks.version = MAKE_NVAPI_VERSION(clockMasks, 1);

		LOG(result = NvAPI_GPU_GetClockBoostMask(NvApiGpuHandles[gpuBusId], &clockMasks));

		if (result == 0)
		{
			NV_GPU_VFP_CURVE vfpCurve = { 0 };

			vfpCurve.version = MAKE_NVAPI_VERSION(vfpCurve, 1);
			memcpy(vfpCurve.mask, clockMasks.mask, sizeof(vfpCurve.mask));

			LOG(result = NvAPI_GPU_GetVFPCurve(NvApiGpuHandles[gpuBusId], &vfpCurve));

			if (result == 0)
			{
				NV_GPU_CLOCK_TABLE clockTable = { 0 };

				clockTable.version = MAKE_NVAPI_VERSION(clockTable, 1);
				memcpy(clockTable.mask, clockMasks.mask, sizeof(clockTable.mask));

				LOG(result = NvAPI_GPU_GetClockBoostTable(NvApiGpuHandles[gpuBusId], &clockTable));

				if (result == 0)
				{
					for (unsigned int i = 0; i < 255; ++i)
					{
						if ((clockMasks.clocks[i].enabled == 1) && (vfpCurve.clocks[i].clockType == 0))
						{
							clockTable.clocks[i].frequencyDeltaKHz = 0;
						}
					}

					LOG(result = NvAPI_GPU_SetClockBoostTable(NvApiGpuHandles[gpuBusId], &clockTable));
				}
			}
		}
	}

	return result;
}

static int LoadCurveFromCSV(unsigned int gpuBusId, const char* filename, unsigned int* count, unsigned int* voltageUV, unsigned int* frequencyKHz)
{
	int result = -1;
	unsigned int load_count = 0;

	FILE* fp = NULL;
	LOG(fp = fopen(filename, "r"));
	if (fp)
	{
		char line[512];
		if (fgets(line, sizeof(line), fp)) // Skip header
		{
			while (fgets(line, sizeof(line), fp) && load_count < 255)
			{
				unsigned int vu, fk;
				if (sscanf(line, "%u,%u", &vu, &fk) == 2)
				{
					if (voltageUV)
						voltageUV[load_count] = vu;
					if (frequencyKHz)
						frequencyKHz[load_count] = fk;
					++load_count;
				}
			}
		}
		LOG(fclose(fp));
		if (count)
			*count = load_count;
		result = 0;
	}
	return result;
}

static int SaveCurveToCSV(unsigned int gpuBusId, const char* filename)
{
	int result = -1;
	unsigned int save_count = 0;
	unsigned int save_voltage[255] = { 0 };
	unsigned int save_frequency[255] = { 0 };

	result = NvApiGetCurve(gpuBusId, &save_count, save_voltage, save_frequency);
	if (result == 0)
	{
		FILE* curve = NULL;
		LOG(curve = fopen(filename, "w"));
		if (curve)
		{
			fprintf(curve, "voltageUV,frequencyKHz\n");
			for (unsigned int i = 0; i < save_count; ++i)
			{
				fprintf(curve, "%u,%u\n", save_voltage[i], save_frequency[i]);
			}
			LOG(fclose(curve));
		}
		else
		{
			result = -1;
		}
	}
	return result;
}

static int SetCurveFromCSV(unsigned int gpuBusId, unsigned int load_count, unsigned int* load_voltage, unsigned int* load_frequency)
{
	int result = -1;

	// Reset to default
	result = NvApiResetCurve(gpuBusId);
	if (result != 0)
		return result;

	// Get default curve
	unsigned int def_count = 0;
	unsigned int def_voltage[255] = { 0 };
	unsigned int def_frequency[255] = { 0 };
	result = NvApiGetCurve(gpuBusId, &def_count, def_voltage, def_frequency);
	if (result != 0)
		return result;

	// Compute deltas
	unsigned int set_count = 0;
	unsigned int set_voltage[255] = { 0 };
	int set_delta[255] = { 0 };
	for (unsigned int j = 0; j < load_count; ++j) {
		for (unsigned int k = 0; k < def_count; ++k) {
			if (load_voltage[j] == def_voltage[k]) {
				set_voltage[set_count] = load_voltage[j];
				set_delta[set_count] = (int)load_frequency[j] - (int)def_frequency[k];
				++set_count;
				break;
			}
		}
	}

	// Set curve with deltas
	if (set_count > 0) {
		result = NvApiSetCurve(gpuBusId, set_count, set_voltage, set_delta);
	}

	return result;
}

void ParseInitArgs(int argc, char* argv[])
{
	int arg = 1;

	while (arg < argc)
	{
		if (_stricmp(argv[arg], "-log") == 0)
		{
			if (arg + 1 < argc)
			{
				LogFileEnable = (atoi(argv[++arg]) != 0);
			}
		}

		++arg;
	}
}

void ParseArgs(int argc, char* argv[])
{
	int arg = 1;

	while (arg < argc)
	{
		if (_stricmp(argv[arg], "-log") == 0)
		{
			if (arg + 1 < argc)
			{
				LogFileEnable = (atoi(argv[++arg]) != 0);
			}
		}
		else if (_stricmp(argv[arg], "-core") == 0)
		{
			if (arg + 3 < argc)
			{
				unsigned int gpuBusId = atoi(argv[++arg]);
				unsigned int pState = atoi(argv[++arg]);
				int frequencyKHz = atoi(argv[++arg]);

				if (NvApiGpuHandles[gpuBusId] != 0)
					NvApiSetCoreClockOffset(gpuBusId, pState, frequencyKHz);
			}
		}
		else if (_stricmp(argv[arg], "-mem") == 0)
		{
			if (arg + 3 < argc)
			{
				unsigned int gpuBusId = atoi(argv[++arg]);
				unsigned int pState = atoi(argv[++arg]);
				int frequencyKHz = atoi(argv[++arg]);

				if (NvApiGpuHandles[gpuBusId] != 0)
					NvApiSetMemoryClockOffset(gpuBusId, pState, frequencyKHz);
			}
		}
		else if (_stricmp(argv[arg], "-cvolt") == 0)
		{
			if (arg + 3 < argc)
			{
				unsigned int gpuBusId = atoi(argv[++arg]);
				unsigned int pState = atoi(argv[++arg]);
				unsigned int voltageUV = atoi(argv[++arg]);

				if (NvApiGpuHandles[gpuBusId] != 0)
					NvApiSetVoltageLock(gpuBusId, voltageUV);
			}
		}
		else if (_stricmp(argv[arg], "-mvolt") == 0)
		{
			if (arg + 3 < argc)
			{
				unsigned int gpuBusId = atoi(argv[++arg]);
				unsigned int pState = atoi(argv[++arg]);
				unsigned int voltageUV = atoi(argv[++arg]);

				if (NvApiGpuHandles[gpuBusId] != 0)
					NvApiSetVoltageLock(gpuBusId, voltageUV);
			}
		}
		else if (_stricmp(argv[arg], "-power") == 0)
		{
			if (arg + 2 < argc)
			{
				unsigned int gpuBusId = atoi(argv[++arg]);
				int power = atoi(argv[++arg]);

				if (NvApiGpuHandles[gpuBusId] != 0)
					NvApiSetPowerLimit(gpuBusId, power);
			}
		}
		else if (_stricmp(argv[arg], "-temp") == 0)
		{
			if (arg + 3 < argc)
			{
				unsigned int gpuBusId = atoi(argv[++arg]);
				unsigned int priority = atoi(argv[++arg]);
				unsigned int tempC = atoi(argv[++arg]);

				if (NvApiGpuHandles[gpuBusId] != 0)
					NvApiSetTempLimit(gpuBusId, (priority != 0), tempC);
			}
		}
		else if (_stricmp(argv[arg], "-fan") == 0)
		{
			if (arg + 3 < argc)
			{
				unsigned int gpuBusId = atoi(argv[++arg]);
				unsigned int fanIndex = atoi(argv[++arg]);
				int speed = atoi(argv[++arg]);

				if (NvApiGpuHandles[gpuBusId] != 0)
				{
					if (NvApiSetFanSpeed(gpuBusId, fanIndex, (speed < 0), (speed >= 0) ? speed : 30) != 0)
						NvApiSetFanSpeed2(gpuBusId, fanIndex, (speed < 0), (speed >= 0) ? speed : 30);
				}
			}
		}
		else if (_stricmp(argv[arg], "-led") == 0)
		{
			if (arg + 3 < argc)
			{
				unsigned int gpuBusId = atoi(argv[++arg]);
				unsigned int type = atoi(argv[++arg]);
				unsigned int brightness = atoi(argv[++arg]);

				if (NvApiGpuHandles[gpuBusId] != 0)
					NvApiSetLedBrightness(gpuBusId, (LedType)type, brightness);
			}
		}
		else if (_stricmp(argv[arg], "-curve") == 0) {
			if (arg + 2 < argc) {
				unsigned int gpuBusId = atoi(argv[++arg]);
				int operation = atoi(argv[++arg]);

				if (NvApiGpuHandles[gpuBusId] != 0) {
					if (operation == 0) {
						NvApiResetCurve(gpuBusId);
					}
					else if (arg + 1 < argc) {
						const char* filename = argv[++arg];

						if (operation == -1) {
							SaveCurveToCSV(gpuBusId, filename);
						}
						else if (operation == 1) {
							unsigned int load_count = 0;
							unsigned int load_voltage[255] = { 0 };
							unsigned int load_frequency[255] = { 0 };

							if (LoadCurveFromCSV(gpuBusId, filename, &load_count, load_voltage, load_frequency) == 0 && load_count > 0) {
								SetCurveFromCSV(gpuBusId, load_count, load_voltage, load_frequency);
							}
						}
					}
				}
			}
		}
		else if (_stricmp(argv[arg], "-restart") == 0)
		{
			NvApiRestartDriver();
		}
		else
		{
			printf("\nInvalid parameter #%d \"%s\"\n", arg, argv[arg]);
		}

		++arg;
	}
}

void PrintUsage()
{
	printf(
		"\n"
		"Usage:\n"
		"-core gpuBusId pState frequencyKHz (frequencykHz: 0 = default; NVIDIA offset)\n"
		"-mem gpuBusId pState frequencyKHz (frequencyKHz: 0 = default; NVIDIA offset)\n"
		"-cvolt gpuBusId pState voltageUV (voltageUV: 0 = default)\n"
		"-mvolt gpuBusId pState voltageUV (voltageUV: 0 = default)\n"
		"-power gpuBusId power (power: NVIDIA offset)\n"
		"-temp gpuBusId priority tempC (priority: 0 = false; 1 = true)\n"
		"-fan gpuBusId fanIndex speed (speed: -1 = default)\n"
		"-led gpuBusId type brightness (type: 0 = logo; 1 = sliBridge)\n"
		"-curve gpuBusId operation [filename.csv] (operation: 0 = reset; -1 = save to csv; 1 = load from csv; filename required for -1 and 1)\n"
		"-log enable (enable: 0 = false; 1 = true = default)\n"
		"-restart\n");
}

int main(int argc, char* argv[])
{
	if (argc > 1)
	{
		ParseInitArgs(argc, argv);

		if (LogFileEnable)
		{
			char exePath[MAX_PATH];
			if (GetModuleFileNameA(NULL, exePath, MAX_PATH) > 0)
			{
				char* lastSlash = strrchr(exePath, '\\');
				if (!lastSlash) lastSlash = strrchr(exePath, '/');
				if (lastSlash)
					strcpy(lastSlash + 1, "log.txt");
				else
					strcpy(exePath, "log.txt");
				LogFile = fopen(exePath, "a");
			}
			else
			{
				LogFile = fopen("log.txt", "a");
			}
		}

		if (NvApi)
		{
			NvApi = false;

			if (NvApiLoad() == 0)
			{
				if (NvApiInit() == 0)
				{
					NvApiEnumGpus();
					NvApi = true;
				}
			}
		}

		ParseArgs(argc, argv);

		if (NvApi)
			NvApiFree();

		if (LogFile)
			fclose(LogFile);
	}
	else
	{
		PrintUsage();
	}

	return EXIT_SUCCESS;
}