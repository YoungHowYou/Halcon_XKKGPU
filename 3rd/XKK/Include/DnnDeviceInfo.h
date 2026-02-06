#ifndef		_DNNDEVICEINFO_H_
#define		_DNNDEVICEINFO_H_

#include "DnnTypes.h"

#ifdef __cplusplus
extern "C" {
#endif	/* __cplusplus */

/**
	@brief 获取显卡设备信息
	如果正常执行返回true,执行失败返回false
	如果存在nvidia的显卡,且显卡型号大于等于1050,不能读取设备信息时则需要升级显卡驱动版本
	@param[out]  pGpuDeviceInfo		 GPU设备信息指针
	*/
	bool	DnnInfo_GetDeviceInfo(NvGpuDeviceInfo* pGpuDeviceInfo);
	bool	DnnInfo_SetGpuLockedClocks(int iDeviceIndex, unsigned int minGpuClockMHz, unsigned int maxGpuClockMHz);
	bool	DnnInfo_ResetGpuLockedClocks(int iDeviceIndex);
	bool	DnnInfo_SetMemoryLockedClocks(int iDeviceIndex, unsigned int minMemClockMHz, unsigned int maxMemClockMHz);
	bool	DnnInfo_ResetMemoryLockedClocks(int iDeviceIndex);

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif