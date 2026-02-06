#ifndef		_DNNINFER_H_
#define		_DNNINFER_H_

#include <stdio.h>
#include "DnnDefine.h"

#ifdef __cplusplus
extern "C" {
#endif	/* __cplusplus */
	/**
	@brief 全局资源初始化函数
	*/
	void	DnnInfer_InitGlobalLog();
	/**
	@brief 全局资源释放函数
	*/
	void	DnnInfer_UnInitGlobalLog();
	/**
	@brief 检查文件对应推理模式所需的动态库是否正常加载
	 如果正常加载返回true,加载失败返回false
	@param[in] iFileType   文件后缀类型 0表示.m文件; 1表示pt文件; 2表示.engine文件, infermode=0
	@param[in] iInferMode  使用什么设备推理 0=intel cpu, 1=nvidia gpu
	*/
	bool	DnnInfer_IsDllValid(int iFileType,int iInferMode);
	/**
	@brief 直接从模型文件中读取推理参数信息
	 如果正常读取返回true,读取失败返回false
	@param[in]  pstrFileName  模型文件路径字符串指针
	@param[out] pInferParam   模型推理参数指针
	*/
	bool	DnnInfer_GetInferParamFromModelFile(const char* pstrFileName, InferenceParameterEx* pInferParam);
	/**
	@brief 直接从模型文件中读取推理参数信息,并以json字符串形式返回,读取失败时返回""
	 如果正常读取返回true,读取失败返回false
	@param[in]  pstrFileName  模型文件路径字符串指针
	@param[out] pJsonBuffer   用于存储Json字符传的字符数组指针
	@param[int] inBufferSize  用于存储Json字符传的字符数组可用长度
	@param[out] iUseBuffer	  返回Json字符串存储到字符数据中的实际长度
	*/
	bool	DnnInfer_GetInferParamFromModelFileV2(const char* pstrFileName,void* pJsonBuffer,int inBufferSize, int* iUseBuffer);
	/**
	@brief 修改模型文件中的推理参数
	 如果正常执行返回true,执行失败返回false
	@param[in]  pstrFileName  模型文件路径字符串指针
	@param[in]  pInferParam   模型推理参数指针
	*/
	bool	DnnInfer_SetInferParamToModelFile(const char* pStrFileName, InferenceParameterEx* pInferParam);
	/**
	@brief 修改模型文件中的推理参数
	 如果正常执行返回true,执行失败返回false
	@param[in]   pstrFileName		 模型文件路径字符串指针
	@param[in]   pstrInferJsonParam   模型推理参数JSON形式字符串
	*/
	bool    DnnInfer_SetInferParamToModelFileV2(const char* pstrFileName,const char* pstrInferJsonParam);
	/**
	@brief 获取显卡设备信息
	如果正常执行返回true,执行失败返回false
	如果存在nvidia的显卡,且显卡型号大于等于1050,不能读取设备信息时则需要升级显卡驱动版本
	@param[out]  pGpuDeviceInfo		 GPU设备信息指针
	*/
	bool	DnnInfer_GetDeviceInfo(GpuDeviceInfo* pGpuDeviceInfo);

	/**
	@brief 初始化模型推理,返回一个推理对象
	如果初始化正常返回一个非空指针,初始化失败时返回一个空指针
	@param[in]   pstrFileName		 模型文件路径字符串指针
	@param[in]   iBatchSize			 推理使用的批处理数
	@param[in]   iInferMode			 推理使用的设备
	@param[in]   iDeviceIndex		 推理设备索引号; 当选择intel-cpu推理时0表示仅使用cpu推理,1表示使用intel-cpu的核显推理, 当选择nvidia-gpu推理时,iDeviceIndex 表示使用第几个显卡推理 
	*/
	void*	DnnInfer_Init(const char* pstrFileName,int iBatchSize,int iInferMode, int iDeviceIndex);
	/**
	@brief 初始化模型推理
	如果初始化正常返回true,初始化失败时返回false
	@param[in]    pDnnInferInfo		 需要执行模型初始化的相关参数
	@param[out]   pInferObject		 返回一个执行初始化对象指针的指针
	@param[out]   pYyErrorMsg		 初始化失败时,返回执行错误信息
	*/
	bool	DnnInfer_InitV2(DnnInferInfo* pDnnInferInfo, void** pInferObject, YYErrorMsg* pYyErrorMsg);
	/**
	@brief 从一个推理对象的获取输入信息
	如果执行正常返回true,执行失败时返回false
	@param[in]    pObject		 推理对象指针
	@param[out]   piWidth		 推理对象推理时将输入转换后的宽度
	@param[out]   piHeight		 推理对象推理时将输入转换后的高度
	@param[out]   piChannel		 推理对象推理时将输入转换后的通道数
	@param[out]   piClassNum		 推理对象推理推理类别总数
	*/
	bool	DnnInfer_GetInputInfo(void* pObject,int* piWidth, int* piHeight, int* piChannel, int* piBatchSize,int* piClassNum);
	/**
	@brief 从一个推理对象的获取推理模型类型
	返回模型类型（分类=0，定位=1，分割=2,空对象=-1）
	@param[in]    pObject		 推理对象指针
	*/
	int		DnnInfer_GetModelType(void* pObject);
	/**
	@brief 从推理模型文件直接获取模型类型
	返回模型类型（分类=0，定位=1，分割=2,空对象=-1）
	@param[in]    pstrFileName		 模型文件路径字符串指针
	*/
	int		DnnInfer_GetModelTypeFromModelFile(const char* pstrFileName);
	/**
	@brief 得到推理对象的错误信息
	返回错误信息的字符串
	@param[in]    pObject		 推理对象指针
	*/
	const	char*  DnnInfer_GetErrorString(void* pObject);
	/**
	@brief 执行分类推理
	如果初始化正常返回true,初始化失败时返回false
	@param[in]    pObject		 推理对象指针
	@param[in]    pInputDatum	 输入原始图像信息,要求连续内存
	@param[out]   pOutputLabel	 返回类别结果信息
	*/
	bool	DnnInfer_Cls_InferDatum(void* pObject, Datum* pInputDatum, Datum* pOutputLabel);
	/**
	@brief 执行分类推理
	如果执行正常返回true,执行失败时返回false
	@param[in]    pObject			 推理对象指针
	@param[in]    pInputDatum		 输入原始图像信息,要求连续内存
	@param[out]   piLabelArray		 返回输入图像对应的类别
	@param[out]   fpProbalityArray	 返回输入图像对应的类别得分
	*/
	bool	DnnInfer_Cls_Infer(void* pObject, Datum* pInputDatum,int* piLabelArray, float* fpProbalityArray);
	/**
	@brief 执行定位推理
	如果执行正常返回true,执行失败时返回false
	默认置信度阈值0.4，nms阈值0.5
	@param[in]    pObject			 推理对象指针
	@param[in]    pInputDatum		 输入原始图像信息,要求连续内存
	@param[out]   pDetResult		 外部开辟的定位结果数组
	@param[out]   iInArraySize		 外部开辟的定位结果数组长度（需要保证大于实际定位数量）
	@param[out]   iUseArraySize		 返回实际定位结果数量
	*/
	bool	DnnInfer_Det_Infer(void* pObject, Datum* pInputDatum, DetResult* pDetResult, int iInArraySize, int* iUseArraySize);
	/**
	@brief 使用自定义的置信度阈值和nms阈值执行定位推理
	默认置信度阈值0.4，nms阈值0.5
	如果执行正常返回true,执行失败时返回false
	@param[in]    pObject			 推理对象指针
	@param[in]    pInputDatum		 输入原始图像信息,要求连续内存
	@param[out]   pDetResult		 外部开辟的定位结果数组
	@param[out]   iInArraySize		 外部开辟的定位结果数组长度（需要保证大于实际定位数量）
	@param[out]   iUseArraySize		 返回实际定位结果数量
	@param[in]    scoreTheshold		 定位得分阈值
	@param[in]    nmsTheshold		 定位框交并比过滤阈值
	*/
	bool	DnnInfer_Det_InferV2(void* pObject, Datum* pInputDatum, DetResult* pDetResult, int iInArraySize, int* iUseArraySize, float scoreTheshold, float nmsTheshold);


	bool	DnnInfer_RDet_Infer(void* pObject, Datum* pInputDatum, RDetResult* pDetResult, int iInArraySize, int* iUseArraySize);


	bool	DnnInfer_RDet_InferV2(void* pObject, Datum* pInputDatum, RDetResult* pDetResult, int iInArraySize, int* iUseArraySize, float scoreTheshold, float nmsTheshold);
	/**
	@brief 执行分割推理
	如果执行正常返回true,执行失败时返回false
	@param[in]    pObject			 推理对象指针
	@param[in]    pInputDatum		 输入原始图像信息,要求连续内存
	@param[out]   pOutputLabel		 分割像素类别结果,结果数据类型为unsigned char,输出形式为 n * 1 * h * w,其中n,h,w与输入图像一致
	*/
	bool	DnnInfer_Seg_Infer(void* pObject, Datum* pInputDatum, Datum* pOutputLabel);

	/**
	@brief 执行分割推理
	如果执行正常返回true,执行失败时返回false
	@param[in]    pObject			 推理对象指针
	@param[in]    pInputDatum		 输入原始图像信息,要求连续内存
	@param[out]   pOutputLabel		 分割像素类别结果,结果数据类型为unsigned char,输出形式为 n * 1 * h * w,其中n,h,w与输入图像一致
	@param[out]   pOutputMaxProb	 分割像素类别结果,结果数据类型为float(返回为0-1.0),输出形式为 n * 1 * h * w,其中n,h,w与输入图像一致
	*/
	bool	DnnInfer_Seg_InferV2(void* pObject, Datum* pInputDatum, Datum* pOutputLabel, Datum* pOutputMaxProb);
	//
	/**
	@brief 执行分割推理
	如果执行正常返回true,执行失败时返回false
	@param[in]    pObject			 推理对象指针
	@param[in]    pInputDatum		 输入原始图像信息,要求连续内存
	@param[out]   pSegResult		 
	*/
	bool	DnnInfer_Seg_InferV3(void* pObject, Datum* pInputDatum, SegResult* pSegResult);


	/**
	@brief 执行分割推理
	如果执行正常返回true,执行失败时返回false
	@param[in]    pObject			 推理对象指针
	@param[in]    pInputDatum		 输入原始图像信息,要求连续内存
	@param[out]   pSegResultV2
	*/
	bool	DnnInfer_Seg_InferV4(void* pObject, const char* pBuffer, int iWidth, int iHeight, int iChannel, int iWidthStep, SegResultV2* pSegResult, bool bOutputProb, bool bZoom);

	/**
	@brief 执行分割推理
	如果执行正常返回true,执行失败时返回false
	@param[in]    pObject			 推理对象指针
	@param[in]    pInputRawDatum		 输入原始图像信息,要求连续内存
	@param[out]   pNormalizeDatum		 NCHW归一化到的结果数据
	@param[out]   pBatchInputShape		 模型推理实际维度数据
	@param[out]   pImageScale			 预缩放尺度信息
	@param[out]   pResizeScale			 预缩放之后二次缩放信息
	@param[out]   pPadTop				 预处理图像PadTop
	@param[out]   pPadBottom			 预处理图像PadBottom
	@param[out]   pPadLeft				 预处理图像PadLeft
	@param[out]   pPadRight				 预处理图像PadRight
	*/
	bool	DnnInfer_Seg_Normalize(void* pObject, Datum* pInputRawDatum, Datum* pNormalizeDatum, Shape* pBatchInputShape, double* pImageScale, double* pResizeScale, int* pPadTop, int* pPadBottom, int* pPadLeft, int* pPadRight);

	/**
	@brief 执行分割推理
	如果执行正常返回true,执行失败时返回false
	@param[in]    pObject				 推理对象指针
	@param[in]    pNormalizeDatum		 NCHW归一化到的结果数据
	@param[in]    pBatchInputShape		 模型推理实际维度数据
	@param[in]    pImageScale			 预缩放尺度信息
	@param[in]    pResizeScale			 预缩放之后二次缩放信息
	@param[in]    pPadTop				 预处理图像PadTop
	@param[in]    pPadBottom			 预处理图像PadBottom
	@param[out]   pSegResult
	*/
	bool	DnnInfer_Seg_NormalizedInfer(void* pObject, Datum* pNormalizedDatum, Shape batchInputShape, double dImageScale, double dResizeScale, int iPadTop, int iPadBottom, int iPadLeft, int iPadRight, SegResult* pSegResult);

	/**
	@brief 输出的分割标签图外接矩形分析
	如果执行正常返回0,输入参数异常返回-1,输入数组长度太小返回-2
	@param[in]    pObject			 推理对象指针
	@param[in]    pOutputLabel		 DnnInfer_Seg_Infer标签图推理输出
	@param[in]    pOutputLabel		 输入标签图
	@param[out]   pSegRectResult	 外部分配的标签图外接矩形数组指针
	@param[out]   iInArraySize		 外部分配的标签图数组大小
	@param[out]   iUseArraySize		 外部分配的标签图数组实际使用大小
	*/
	int		DnnInfer_Seg_Label2Rect(void* pObject, Datum* pOutputLabel, SegRectResult* pSegRectResult, int iInArraySize, int* iUseArraySize);

	/**
	@brief 输出的分割标签图外接矩形分析
	如果执行正常返回0,输入参数异常返回-1,输入数组长度太小返回-2
	@param[in]    pObject			 推理对象指针
	@param[in]    pSegResult		 DnnInfer_Seg_InferV3推理输出
	@param[in]    pOutputLabel		 输入推理的标签图
	@param[in]    imageWidth		 标签图对应的输入图像的宽度
	@param[in]    imageHeight		 标签图对应的输入图像的高度
	@param[out]   pSegRectResult	 外部分配的标签图外接矩形数组指针
	@param[out]   iInArraySize		 外部分配的标签图数组大小
	@param[out]   iUseArraySize		 外部分配的标签图数组实际使用大小
	*/
	int		DnnInfer_Seg_Label2RectV2(void* pObject, SegResult* pSegResult, int imageWidth, int imageHeight, SegRectResult* pSegRectResult, int iInArraySize, int* iUseArraySize);


	/**
	@brief 输出的分割标签图外接矩形分析
	如果执行正常返回0,输入参数异常返回-1,输入数组长度太小返回-2
	@param[in]    pObject			 推理对象指针
	@param[in]    pSegResultV2		 DnnInfer_Seg_InferV4推理输出
	@param[in]    pOutputLabel		 输入推理的标签图
	@param[in]    imageWidth		 标签图对应的输入图像的宽度
	@param[in]    imageHeight		 标签图对应的输入图像的高度
	@param[out]   pSegRectResult	 外部分配的标签图外接矩形数组指针
	@param[out]   iInArraySize		 外部分配的标签图数组大小
	@param[out]   iUseArraySize		 外部分配的标签图数组实际使用大小
	*/
	int		DnnInfer_Seg_Label2RectV3(void* pObject, SegResultV2* pSegResult, int imageWidth, int imageHeight, SegRectResult* pSegRectResult, int iInArraySize, int* iUseArraySize);
	
	/**
	@brief 执行分割推理
	如果执行正常返回true,执行失败时返回false
	@param[in]    pObject			 推理对象指针
	@param[in]    pInputDatum		 输入原始图像信息,要求连续内存
	@param[out]   pOutputLabel		 异常像素前景背景分类,结果数据类型为uchar,输出形式为 n * 1 * h * w,其中n,h,w与输入图像一致
	*/
	bool	DnnInfer_AD_Infer(void* pObject, Datum* pInputDatum, Datum* pOutputLabel, float fPixelThshold = 0.2);
	
	/**
	@brief 执行分割推理
	如果执行正常返回true,执行失败时返回false
	@param[in]    pObject			 推理对象指针
	@param[in]    pInputDatum		 输入原始图像信息,要求连续内存
	@param[out]   pOutputLabel		 异常像素前景背景分类,结果数据类型为uchar,输出形式为 n * 1 * h * w,其中n,h,w与输入图像一致
	@param[out]   pOutputProb		 异常像素前景背景概率值,结果数据类型为float,输出形式为 n * 1 * h * w,其中n,h,w与输入图像一致
	*/

	bool	DnnInfer_AD_InferV2(void* pObject, Datum* pInputDatum, Datum* pOutputLabel,Datum* pOutputProb, float fPixelThshold = 0.2);

	/**
	@brief 释放推理对象
	@param[in]    pObject			 推理对象指针
	*/
	void	DnnInfer_Close(void* pObject);
	/**
	@brief 获取指定类别索引对应的类别名称,iLabelIndex错误时返回false
	正常获取返回true,iLabelIndex < 0 或者大于推理对象所对应的最大推理类别索引时获取错误返回false
	@param[in]     pObject			 推理对象指针
	@param[out]    pstrLabelNames	 返回类别名称的字符数组指针		 
	@param[int]    pObject			 传入的指定类别索引
	*/
	bool	DnnInfer_GetLabelName(void* pObject, char* pstrLabelNames, int iLabelIndex);
	/**
	@brief 获取推理对象的推理类别数量
	返回推理对象对应的类别数量
	@param[in]     pObject			 推理对象指针
	*/
	int		DnnInfer_GetClassNum(void* pObject);
#ifdef __cplusplus
}
#endif  /* __cplusplus */
#endif
