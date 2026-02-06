#pragma once
#ifndef		DNNOCR_H
#define		DNNOCR_H

#include <stdio.h>

#define  DNNOCR_RET_OK	 0 //正常执行
#define  DNNOCR_RET_FAILED -1 //未正常执行

struct TextInfo
{
	float position[4][2]; // 文本定位框的四个顶点坐标，支持任意角度
};

struct OcrInfo
{
	char  strOcr[256]; // 文本识别结果
	float score;	   // 文本识别概率得分
};


struct OcrResult
{
	TextInfo text_info; //文本区域旋转矩形坐标
	OcrInfo  ocr_info;	//文本内容
};

struct OcrInfoV2
{
	char  strOcr[256];  // 文本识别结果
	float score;	    // 文本识别概率得分
	int	  ocrCount;		//文本识别字符个数
	float xPos[256];    // 文本横坐标
	float xPosErrRange; //文本横坐标起始误差范围
	float ocrConf[256];	//字符概率
};

struct OcrResultV2
{
	TextInfo   text_info;    //文本区域旋转矩形坐标
	OcrInfoV2  ocr_info;	//文本内容
};


#ifdef __cplusplus
extern "C" {
#endif	/* __cplusplus */
	int		DnnOcr_InitGlobalLog();
	int		DnnOcr_UnInitGlobalLog();
	int		DnnOcr_Det_Init(const char* szDetModelFile,int iInferMode, int iDeviceIndex, void** ppObject);
	int		DnnOcr_Det_InitV2(const char* szDetModelFile, int iInferMode, int iDeviceIndex,int iMaxSizeLen, void** ppObject);
	int		DnnOcr_Rec_Init(const char* szRecModelFile, int iInferMode,int iDeviceIndex, void** ppObject);
	int		DnnOcr_DetRec_Init(const char* szDetModelFile, const char* szRecModelFile, int iInferMode, int iDeviceIndex, void** ppObject);
	int		DnnOcr_DetRec_InitV2(const char* szDetModelFile, const char* szRecModelFile, int iInferMode, int iDeviceIndex, int iMaxSizeLen, void** ppObject);
	int		DnnOcr_UnInit(void* pObject);
	int		DnnOcr_Execute(void* pObject, void* pImageBuffer, int iWidth, int iHeight, int iChannel, OcrResult* pOcrResultArr, int iArraySize, int* iUseArraySize);
	int		DnnOcr_ExecuteV2(void* pObject, void* pImageBuffer, int iWidth, int iHeight, int iChannel, OcrResultV2* pOcrResultArr, int iArraySize, int* iUseArraySize);
#ifdef __cplusplus
}
#endif  /* __cplusplus */
#endif
