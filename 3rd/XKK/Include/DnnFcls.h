#ifndef		_DFLCLS_H_
#define		_DFLCLS_H_

#include <stdio.h>

#define  DFCLS_RET_OK			 0  //正常执行
#define  DFCLS_RET_FAILED		 -1  //执行错误
#define  DFCLS_RET_UnknownError	 -2 //未知错误
#define  DFCLS_RET_NullError	 -3 //对象为空
#define  DFCLS_RET_FileNotExist  -4 //文件不存在

#ifdef __cplusplus
extern "C" {
#endif	/* __cplusplus */
	
	int	  DFCls_InitGlobalLog();

	int	  DFCls_UnInitGlobalLog();
	//从注册文件读取当前是什么模型产生的注册文件
	int	  DFCls_GetUseModelTypeFromRegisterFile(const char* szRegisterFile, int* iModelType,int* iUseModelType);
	//初始化模型，并指定推理设备,iUseModelType: 0 = 小模型,1= 中模型，2 = 大模型
	int   DFCls_Init(int iUseModelType, int iInferMode, int iDeviceIndex, void** ppObject);
	//保存注册类别文件
	int	  DFCls_SaveRegisterFile(void* pObject,const char* strFileName);
	//导入类别注册文件
	int	  DFCls_LoadRegisterFile(void* pObject, const char* strFileName);
	//释放推理对象
	int   DFCls_UnInit(void* pObject);
	//注册模板图像
	int   DFCls_Register(void* pObject,int iLabel, const char* strLabelName, const char* pBuffer, int iWidth ,int iHeight, int iChannel, int iWidthStep);
	//自动优化注册模板图像
	int   DFCls_OptimizeRegister(void* pObject, int iLabel, const char* strLabelName, const char* pBuffer, int iWidth, int iHeight, int iChannel, int iWidthStep,float fMinScoreLimit);
	//执行推理，并检索已注册的图像，得到最大概率类别和得分
	int   DFCls_Infer(void* pObject, const char* pBuffer, int iWidth, int iHeight, int iChannel,int iWidthStep, int* iInferLabel, char* strLabelName, float* fScore);
	//执行推理，判断是指定类别的概率
	//int   DFCls_InferV2(void* pObject, char* pBuffer, int iWidth, int iHeight, int iChannel, int iTargetLabel, int* iInferLabel, char* strLabelName, float* fScore);
	
#ifdef __cplusplus
}
#endif  /* __cplusplus */
#endif
