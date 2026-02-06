#ifndef		_DNNDEFINE_H_
#define		_DNNDEFINE_H_

#include "DnnTypes.h"

#ifdef __cplusplus
extern "C" {
#endif	/* __cplusplus */
	/**
	@brief 创建一个模型维度信息
	返回一个无参数的维度信息
	*/
	Shape					Shape_CreateV1();
	/**
	@brief 带参数创建一个模型维度信息
	@param[in] n  图像数量
	@param[in] c  图像通道数
	@param[in] h  图像高度
	@param[in] w  图像宽度
	*/
	Shape					Shape_CreateV2(unsigned int n, unsigned int c, unsigned int h, unsigned int w);
	/**
	@brief 计算维度的数据总数
	返回 n * c * h * w结果
	*/
	unsigned long long		Shape_Count(Shape* shape);
	/**
	@brief 默认构造一个Datum
	返回Datum 指针
	*/
	Datum*					Datum_Create();
	/**
	@brief 默认数据的单位长度构造一个Datum
	@param[in] itemSize    数据的单位长度(unsigned char =1 float=4)
	返回Datum 指针
	*/
	Datum*					Datum_CreateV2(int itemSize);
	/**
	@brief 传入一个外部构造的buffer信息构造一个Datum
	返回Datum 指针
	@param[in] pData		外部分配的buffer内存地址
	@param[in] shape		外部分配数据的维度信息
	@param[in] itemSize     数据的单位长度(unsigned char =1 float=4)
	*/
	Datum*					Datum_CreateV3(void* pData, Shape shape, int itemSize);
	/**
	@brief 安全的获取Datum的Buffer指针
	返回Datum的data指针,当Datum 指针执行的data=NULL,自动分配合适的内存
	@param[in] blob			Datum指针
	@param[in] shape		外部分配数据的维度信息
	*/
	void*					Datum_GetData(Datum* blob);
	/**
	@brief 安全的重新分配Datum内存
	@param[in] blob			Datum指针
	@param[in] shape		重新分配的维度信息
	*/
	void					Datum_Reshape(Datum* blob, Shape s);
	/**
	@brief 安全的重新分配Datum内存
	@param[in] blob				 Datum指针
	@param[in] iDataItemSize     更新的数据单位长度(unsigned char =1 float=4)
	*/
	void					Datum_SetDataItemSize(Datum* blob, int iDataItemSize);
	/**
	@brief 释放Datum的内存
	@param[in] blob				 Datum指针
	*/
	void					Datum_Destroy(Datum* blob);
#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif
