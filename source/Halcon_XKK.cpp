// Halcon_Hik.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//
#include "windows.h"
#include "stdio.h"
#include <stdlib.h> 
#include <string>
#include <fstream>
#include<conio.h>
#include<iostream>
#include <vector> 
#include <filesystem>
#include "Halcon_XKK.h"


#ifndef __APPLE__
#  include "HalconCpp.h"
#  include "HDevThread.h"
#  if defined(__linux__) && (defined(__i386__) || defined(__x86_64__)) \
                         && !defined(NO_EXPORT_APP_MAIN)
#    include <X11/Xlib.h>
#  endif
#else
#  ifndef HC_LARGE_IMAGES
#    include <HALCONCpp/HalconCpp.h>
#    include <HALCONCpp/HDevThread.h>
#  else
#    include <HALCONCppxl/HalconCpp.h>
#    include <HALCONCppxl/HDevThread.h>
#  endif
#  include <stdio.h>
#  include <HALCON/HpThread.h>
#  include <CoreFoundation/CFRunLoop.h>
#endif
#include "DnnDefine.h"
#include "DnnInfer.h"
#include "opencv2/opencv.hpp"
using namespace std;
using namespace HalconCpp;
void* XKKhandle[255];

struct ClassifyResult
{
	int		iLabel;
	float	fProbility;
	std::string	 strClassName;
};
//static 
Datum *pOutputLabel;

cv::Mat HImageToMat(HObject &H_img)
{
	cv::Mat cv_img;
	HTuple channels, w, h;

	CountChannels(H_img, &channels);

	if (channels.I() == 1)
	{
		HTuple pointer;
		GetImagePointer1(H_img, &pointer, nullptr, &w, &h);
		int width = w.I(), height = h.I();
		int size = width * height;
		cv_img = cv::Mat::zeros(height, width, CV_8UC1);
		memcpy(cv_img.data, (void*)(pointer.L()), size);
	}

	else if (channels.I() == 3)
	{
		HTuple pointerR, pointerG, pointerB;
		GetImagePointer3(H_img, &pointerR, &pointerG, &pointerB, nullptr, &w, &h);
		int width = w.I(), height = h.I();
		int size = width * height;
		cv_img = cv::Mat::zeros(height, width, CV_8UC3);
		uchar* R = (uchar*)(pointerR.L());
		uchar* G = (uchar*)(pointerG.L());
		uchar* B = (uchar*)(pointerB.L());
		for (int i = 0; i < height; ++i)
		{
			uchar *p = cv_img.ptr<uchar>(i);
			for (int j = 0; j < width; ++j)
			{
				p[3 * j] = B[i * width + j];
				p[3 * j + 1] = G[i * width + j];
				p[3 * j + 2] = R[i * width + j];
			}
		}
	}
	return cv_img;
}


void GB2312_to_UTF8(const char* gb2312, string& utf8_str)
{
	int len = MultiByteToWideChar(CP_ACP, 0, gb2312, -1, NULL, 0);
	wchar_t* wstr = new wchar_t[len + 1];
	memset(wstr, 0, len + 1);
	MultiByteToWideChar(CP_ACP, 0, gb2312, -1, wstr, len);
	len = WideCharToMultiByte(CP_UTF8, 0, wstr, -1, NULL, 0, NULL, NULL);
	char* str = new char[len + 1];
	memset(str, 0, len + 1);
	WideCharToMultiByte(CP_UTF8, 0, wstr, -1, str, len, NULL, NULL);
	delete[] wstr;
	utf8_str = str;
	delete[] str;
	return;
}

//int main()
//{
//	char gb2312[] = "中文";
//	int gb2312len = strlen(gb2312);
//	int utf8len = 3 * gb2312len + 1;  // UTF-8编码的最大长度是GB2312编码长度的3倍
//	char *utf8 = malloc(utf8len);     // 分配足够的内存来存储转换后的UTF-8编码
//
//	if (gb2312_to_utf8(gb2312, gb2312len, utf8, utf8len) > 0) 
//	{
//		printf("UTF-8编码：%s\n", utf8);
//	}
//}




Herror HDnnInfer_Init(Hproc_handle proc_handle)
{
	Hcpar *dict;
	INT4_8 num;
	HAllocStringMem(proc_handle, 1024);
	HGetPPar(proc_handle, 1, &dict, &num);
	HTuple hv_DictHandle(dict, 1);
	HTuple pstrFileName; 
	HTuple iBatchSize;
	HTuple iInferMode;
	HTuple iDeviceIndex;
	HTuple HandleIndex;

	GetDictTuple(hv_DictHandle, u8"工程路径", &pstrFileName);
	GetDictTuple(hv_DictHandle, u8"批处理数", &iBatchSize);
	GetDictTuple(hv_DictHandle, u8"使用设备", &iInferMode);
	GetDictTuple(hv_DictHandle, u8"推理设备索引", &iDeviceIndex);
	GetDictTuple(hv_DictHandle, u8"工程序号", &HandleIndex);
	
	DnnInferInfo pDnnInferInfo;
	pDnnInferInfo.iBatchSize = iBatchSize.I();
	pDnnInferInfo.iDeviceIndex = iDeviceIndex.I();
	pDnnInferInfo.iInferMode = iInferMode.I();
	char relativePath[_MAX_PATH];
	char absolutePath[_MAX_PATH];
	strcpy_s(relativePath, pstrFileName.S());

	char* result = _fullpath(absolutePath, relativePath, _MAX_PATH);
	if (result == NULL) {
		return 99999;
	}
	strcpy_s(pDnnInferInfo.strModelFile, result);

	YYErrorMsg pYyErrorMsg;
	bool ret = DnnInfer_InitV2(&pDnnInferInfo, &XKKhandle[HandleIndex.I()], &pYyErrorMsg);
	if (ret)
	{
			pOutputLabel = Datum_CreateV2(1);
			HTuple  hv_DictHandles;
			CreateDict(&hv_DictHandles);

			HTuple  BB;
			int	num = DnnInfer_GetClassNum(XKKhandle[HandleIndex.I()]);
			for (int N = 0; N < num; N = N + 1)
			{
				char pstrLabelNames[255];
				string  utf8lable;
				bool ret = DnnInfer_GetLabelName(XKKhandle[HandleIndex.I()], pstrLabelNames, N);
				GB2312_to_UTF8(pstrLabelNames, utf8lable);
				const char* utf8_strlable = utf8lable.c_str();
				
				BB = N;
				SetDictTuple(hv_DictHandles, u8"类别名"+BB, utf8_strlable);

			}

			SetDictTuple(hv_DictHandle, u8"类别名", hv_DictHandles);

			return H_MSG_TRUE;

	}
	else
	{
		string  utf8;
		GB2312_to_UTF8(pYyErrorMsg.strErrorMsg, utf8);
		const char *utf8_str = utf8.c_str();
		SetDictTuple(hv_DictHandle, u8"报错", utf8_str);

		return 10000;
	}



}

Herror HDnnInfer_Cls_Infer(Hproc_handle proc_handle)
{
	Hcpar *dict;
	INT4_8 num;
	HAllocStringMem(proc_handle, 1024);
	HGetPPar(proc_handle, 1, &dict, &num);
	HTuple hv_DictHandle(dict, 1);
	HTuple HandleIndex;
	HObject iMAGE;
	GetDictObject( &iMAGE, hv_DictHandle, u8"输入图");
	GetDictTuple(hv_DictHandle, u8"工程序号", &HandleIndex);

	HTuple  hv_Channels;
	CountChannels(iMAGE, &hv_Channels);
	
	cv::Mat CV_Data = HImageToMat(iMAGE);
	Shape shape = Shape_CreateV2(1, hv_Channels.I(), CV_Data.cols, CV_Data.rows);
	Datum*  inputData = Datum_CreateV3((char*)CV_Data.data, shape, 1);

	int iLabel[255];
	float fpProbility[255];
	bool ret = DnnInfer_Cls_Infer(XKKhandle[HandleIndex.I()], inputData, iLabel, fpProbility);
	HTuple HandleIndexs= iLabel[0];
	HTuple hv_DictHandles;
	GetDictTuple(hv_DictHandle, u8"类别名", &hv_DictHandles);
	HTuple utf8_strlable;
	GetDictTuple(hv_DictHandles, u8"类别名" + HandleIndexs, &utf8_strlable);
	SetDictTuple(hv_DictHandle, u8"类别", utf8_strlable);
	SetDictTuple(hv_DictHandle, u8"置信度", fpProbility[0]);

	//SetDictTuple(hv_DictHandle, u8"类别", u8"类别名" + HandleIndexs);


	if (ret)
	{
		return H_MSG_TRUE;

	}
	else
	{
		return 10000;
	}


}

Herror HDnnInfer_Seg_Infer(Hproc_handle proc_handle)
{
	Hcpar *dict;
	INT4_8 num;
	HAllocStringMem(proc_handle, 1024);
	HGetPPar(proc_handle, 1, &dict, &num);
	Hkey out_obj_key, out_image_key0, out_image_key1, out_image_key2;

	HTuple hv_DictHandle(dict, 1);
	HTuple HandleIndex;
	HObject iMAGE;
	GetDictObject(&iMAGE, hv_DictHandle, u8"输入图");
	GetDictTuple(hv_DictHandle, u8"工程序号", &HandleIndex);

	HTuple  hv_Channels;
	CountChannels(iMAGE, &hv_Channels);

	cv::Mat CV_Data = HImageToMat(iMAGE);
	
	Shape shape = Shape_CreateV2(1, hv_Channels.I(), CV_Data.rows, CV_Data.cols);
	Datum*  inputData = Datum_CreateV3((char*)CV_Data.data, shape, 1);


	int type =DnnInfer_GetModelType(XKKhandle[HandleIndex.I()]);
	if (type == 2 | type == 4)
	{
		SetDictTuple(hv_DictHandle, u8"模型类型", u8"分割");
		bool ret = DnnInfer_Seg_Infer(XKKhandle[HandleIndex.I()], inputData, pOutputLabel);
		if (ret)
		{
		}
		else
		{
			return 10000;
		}
		Himage outimage0;
		//HBYTE* BufferD;

		HCkP(HNewImage(proc_handle, &outimage0, BYTE_IMAGE, pOutputLabel->shape.W, pOutputLabel->shape.H));
		memcpy(outimage0.pixel.b, pOutputLabel->data, pOutputLabel->shape.W * pOutputLabel->shape.H);
		HCrObj(proc_handle, 1, &out_obj_key);
		HPutDImage(proc_handle, out_obj_key, 1, &outimage0, FALSE, &out_image_key0);//图像输出
		HPutRect(proc_handle, out_obj_key, outimage0.width, outimage0.height);
		if (ret)
		{
			return H_MSG_TRUE;
		}
		else
		{
			return 10000;
		}
	}
	else if (type == 0)
	{
		SetDictTuple(hv_DictHandle, u8"模型类型", u8"分类");

		int iLabel[255];
		float fpProbility[255];
		bool ret = DnnInfer_Cls_Infer(XKKhandle[HandleIndex.I()], inputData, iLabel, fpProbility);
		HTuple HandleIndexs = iLabel[0];
		HTuple hv_DictHandles;
		GetDictTuple(hv_DictHandle, u8"类别名", &hv_DictHandles);
		HTuple utf8_strlable;
		GetDictTuple(hv_DictHandles, u8"类别名" + HandleIndexs, &utf8_strlable);
		SetDictTuple(hv_DictHandle, u8"类别", utf8_strlable);
		SetDictTuple(hv_DictHandle, u8"置信度", fpProbility[0]);

		//SetDictTuple(hv_DictHandle, u8"类别", u8"类别名" + HandleIndexs);


		if (ret)
		{
			return H_MSG_TRUE;

		}
		else
		{
			return 10000;
		}
	}
	else
	{
		return 10000;

	}


}


int main()
{
	//void* TT;

	//TT = DnnInfer_Init(".\Model_cls.m", 1, 0, 0);
	DnnInferInfo pDnnInferInfo;
	pDnnInferInfo.iBatchSize = 1;
	pDnnInferInfo.iDeviceIndex = 0;
	strcpy_s(pDnnInferInfo.strModelFile, "D:\\DESK\\Source\\Halcon_opencv\\dl_Halcon_XKK\\examples\\Model_seg2.m");
	pDnnInferInfo.iInferMode = 0;
	void* pInferObject;

	YYErrorMsg pYyErrorMsg;
		bool a=	DnnInfer_InitV2( &pDnnInferInfo, &pInferObject, &pYyErrorMsg);

		std::cout << a << std::endl; // 输出 1

		std::cout << "按回车键继续...";
		std::cin.get(); // 等待用户按下回车键
		std::cout << "继续执行程序..." << std::endl;

	if (pInferObject != NULL)
	{
		return 0;

	}
	else
	{
		return 10000;
	}





}
