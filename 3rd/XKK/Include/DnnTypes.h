#pragma once
#ifndef		_DNNTYPES_H_
#define		_DNNTYPES_H_
#include <stdio.h>
#include <malloc.h>

#define LENGTH 256
#define LABEL_NAME_LENGTH	(32)
#define MAX_GPU_COUNT 8
#define CLS_MODEL_BASE (10)
#define SEG_MODEL_BASE (10)
#define DET_MODEL_BASE (0)
#define FILTER_MODEL_BASE (0)
#define RDET_MODEL_BASE (0)
#define AD_MODEL_BASE (0)
#define	PER_MODEL_MAX_COUNT	(10)

enum DNN_MODEL_TYPE
{
	DNN_MODEL_TYPE_CLS = 0,
	DNN_MODEL_TYPE_DET = 1,
	DNN_MODEL_TYPE_SEG = 2,
	DNN_MODEL_TYPE_KEYPOINT = 3,
	DNN_MODEL_TYPE_FILTER = 4,
	DNN_MODEL_TYPE_OCR = 5,
	DNN_MODEL_TYPE_RDET = 6,
	DNN_MODEL_TYPE_AD = 7,
	DNN_MODEL_TYPE_FCLS = 8,
};

enum DNN_MODEL_FILE_TYPE
{
	DNN_MODEL_CAFFE = 0,
	DNN_MODEL_TORCH = 1,
	DNN_MODEL_TENSORRT = 2,
	DNN_MODEL_ONNX = 3,
	DNN_MODEL_MDATA = 4,
};


#ifndef _TrainInfo_
#define _TrainInfo_
struct TrainInfo {
	float	loss;										//训练损失值
	float	accuracy;									//用户指定iou阈值,其值=准确率*召回率(Precison * Recall)
	int		record_index;								//训练执行的轮数
	bool	is_detection;								//是否是训练定位模型
	float	mAP;										//coco 计算方式下的 map@0.5:0.95
	float	mAP50;										//coco 计算方式下的 map@0.5
	float	mAP75;										//coco 计算方式下的 map@0.75
	float	mIOU;										// 检出定位的与目标的平均iou
};
#endif

#ifndef _DetResult_
#define _DetResult_
struct DetResult
{
	int		image_id;									//批处理推理结果的图像编号
	int		label;										//定位类别编号
	char	name[LABEL_NAME_LENGTH];					//定位类别名称
	float	score;										//定位类别得分
	int		left;										//定位框的左上坐标的列坐标
	int		top;										//定位框的左上坐标的行坐标
	int		height;										//定位框的高度
	int		width;										//定位框的宽度
};
#endif

#ifndef _RDetResult_
#define _RDetResult_
struct RDetResult
{
	int		image_id;									//批处理推理结果的图像编号
	int		label;										//定位类别编号
	char	name[LABEL_NAME_LENGTH];					//定位类别名称
	float	score;										//定位类别得分
	int		center_x;									//定位框的左上坐标的列坐标
	int		center_y;									//定位框的左上坐标的行坐标
	int		height;										//定位框的高度
	int		width;										//定位框的宽度
	float	angle;										//定位框角度
};
#endif

#ifndef _GpuDeviceInfo_
#define _GpuDeviceInfo_
struct GpuDeviceInfo
{
	int	 gpu_count;										//有效的gpu数
	char gpu_name[MAX_GPU_COUNT][LENGTH];				//gpu名称
	int	 gpu_memory_size[MAX_GPU_COUNT];				//单位MB
	int  gpu_sharedMemPerBlock[MAX_GPU_COUNT];			//单位KB
	int  gpu_maxThreadsPerBlock[MAX_GPU_COUNT];
};
#endif

#ifndef _YYErrorMsg_
#define _YYErrorMsg_
struct YYErrorMsg
{
	char	strErrorMsg[1024];							//错误信息
};
#endif

#ifndef _DnnInferInfo_
#define _DnnInferInfo_
struct DnnInferInfo
{
	char	strModelFile[256];							//模型文件路径
	int		iBatchSize;									//模型推理使用的批处理数
	int		iInferMode;									//推理使用的设备类型
	int		iDeviceIndex;								//推理使用的设备索引号
};
#endif

#ifndef _Shape_
#define _Shape_
struct Shape
{
	unsigned int N;										//批处理数
	unsigned int C;										//向量维度
	unsigned int H;										//特征图高度
	unsigned int W;										//特征图宽度
};
#endif // !_Shape_

#ifndef _SegResult_
#define _SegResult_
struct SegResult
{
	unsigned char* pLabel;								//输出尺寸: inferShape.N * 1 * inferShape.H * inferShape.W
	float* pProb;										//输出尺寸: inferShape.N * LabelNum * inferShape.H * inferShape.W
	Shape		inferShape;								//结果尺寸
	int			offsetX;								//推理结果与原图宽度方向的偏移   
	int			offsetY;								//推理结果与原图高度方向的偏移 
	double		dScale;									//推理结果与原图尺寸的缩放比例 
};
#endif


#ifndef _SegResultV2_
#define _SegResultV2_
struct SegResultV2
{
	unsigned char* pLabel;								//输出尺寸: inferShape.N * 1 * inferShape.H * inferShape.W
	void*		pProb;									//输出尺寸: inferShape.N * LabelNum * inferShape.H * inferShape.W
	int			iBatchSize;								//批处理数
	int			iLabelNum;								//类别数
	int			iHeight;								//输出高度
	int			iWidth;									//输出宽度
	int			iWidthStep;
	int			iProbType;								//0表示概率输出为float*,1表示概率输出为量化到unsigned char输出
	int			iProbVaild;								//概率图是否有效
};
#endif

#ifndef _SegRectResult_
#define _SegRectResult_
struct SegRectResult
{
	int		image_id;									//批处理推理结果的图像编号
	int		label;										//分割区域结果类别
	int		rect_left;									//分割目标的最小外接矩形左上坐标
	int		rect_top;									//分割目标的最小外接矩形左上坐标
	int		rect_height;								//分割目标的最小外接矩形高度
	int		rect_width;									//分割目标的最小外接矩形宽度
	float   rotatedrect_points[8];						//分割目标的最小外接旋转矩形四个顶点坐标
	float   rotatedrect_center[2];						//分割目标的最小外接旋转矩形的中心坐标
	float   rotatedrect_angle;							//分割目标的最小外接旋转矩形的旋转角度
	int		contour_area;								//分割目标的多边形面积
	int		contour_arclength;							//分割目标的多边形面积
};
#endif

#ifndef _Datum_
#define _Datum_
// 张量数据结构
typedef struct {
	void* data;                   // 数据指针
	Shape shape;                  // 数据形状

	int data_item_size;           // 单个数据项的字节大小（如float=4, int=4等）
	int alloc;                    // 标记内存是否由本结构体分配管理（0=外部管理，1=内部分配）

	size_t allocated_bytes;      // 实际分配的内存大小（包含超额分配和对齐）
	size_t actual_bytes;         // 数据实际需要的字节大小（shape.size * data_item_size）
} Datum;
#endif // !_Datum_


#ifndef _NvSingleGpuDeviceInfo_
#define _NvSingleGpuDeviceInfo_
struct NvSingleGpuDeviceInfo
{
	char			 gpu_name[LENGTH];					//gpu名称
	unsigned int	 gpu_memory_size;					//单位MB
	unsigned int	 gpu_defaultGpuClockMhz;			//gpu标准频率,单位Mhz
	unsigned int     gpu_maxGpuClockMhz;				//gpu最大频率,单位Mhz
	unsigned int	 gpu_maxMemoryClockRate;			//gpu最大内存频率,单位Mhz
	int				 gpu_cudaComputeCapabilityMajor;
	int				 gpu_cudaComputeCapabilityMinor;
};
#endif

#ifndef _NvGpuDeviceInfo_
#define _NvGpuDeviceInfo_
struct NvGpuDeviceInfo
{
	unsigned int	 gpu_count;
	NvSingleGpuDeviceInfo gpu_DeviceInfos[MAX_GPU_COUNT];
};
#endif



#ifndef _TrainingParameter_
#define _TrainingParameter_
struct TrainingParameter
{
	//enhance relate
	bool		flip;
	bool		blur;
	bool		hsv;
	bool		transform;
	bool		crop;
	//train information
	int			train_size;//100000
	int			kLogInterval;//100
	int			save_model_iterval;//1000
	int			batch_size;
	//model relate need to write to file
	//如果参数不相同将进行重新训练
	int			use_model_type;//0: small model; 1: medium model; 2: big model
	int			channel;
	int			height;
	int			width;

	char		data_file_root[LENGTH];
	char		val_data_file_root[LENGTH];
	//添加容易出错的图像，每个batch保证一定比率添加到训练中
	char		harddata_file_root[LENGTH];
	float		input_scale;//1

	float		learn_rate;//0.01

	//save relate
	char		pretrained_model_path[LENGTH];
	char		save_model_path[LENGTH];

	int			train_iter;			//训练迭代轮数
	bool		save_interval_flag;	//是否保存训练过程中文件
	bool		vflip;				//是否使用上下翻转
	float		max_rotate_angle;	//使用旋转增强时最大旋转角度(+-范围)
	int			loss_type;			//训练loss_type
	float		image_scale;		//图像训练前预缩放比例
	int			infer_height;		//推理时模型输入尺寸高度
	int			infer_width;		//推理时模型输入尺寸宽度
	double		label_smooth;		//是否平滑类别标签，（即人为预估标记偏差）
	bool		in_memory_train;	//是否在内存中训练
	int			model_type;			//增加模型类别,0表示分类,1表示定位，2表示分割
	bool		with_prob;			//推理时是否要输出概率
	double		crop_min_scale;		//如果启用crop增强，最大的随机尺度
	double		crop_max_scale;		//如果启用crop增强，最小的随机尺度
	int			vendor;
	bool		bg_fg_model;		//是否强制开启提前景模式
	bool		ocr_mode;			//是否开启ocr训练模式
	bool		finetuning;			//是否启用微调
	int			max_det_num;		//最多检测目标数量
};
#endif

#ifndef _InferenceParameter_
#define _InferenceParameter_
struct InferenceParameterEx
{
	int			use_model_type;		//模型类型
	int			batch_size;			//批处理数
	int			input_channel;		//模型输入通道数
	int			input_width;		//模型输入宽度
	int			input_height;		//模型输入高度
	int			label_num;			//模型输出类别总数
	double		input_scale;		//模型输出类别总数
	int			model_type;			//增加模型类别,0表示分类,1表示定位，2表示分割
	float		mean_values[4];		//模型输入归一化均值
	float		scale_value[4]; 	//模型输入归一化方差
	int			input_count; 		//输入节点数量
	char		input_name[3][64]; 	//输入节点名称
	int			output_count; 		//输出节点数量
	char		output_name[3][64]; //输出节点名称
	double		image_scale;		//输出图像缩放尺寸
	int			vendor;
};
#endif

#ifndef _NormalizeInfo_
#define _NormalizeInfo_
struct NormalizeParams
{
	Shape	infer_shape;				//模型推理实际尺寸
	int		image_scale;				//输入处理预缩放尺寸
	int		channels;					//模型输入通道数
	float	mean_values[4];				//模型归一化均值
	float	scale_value[4];				//模型归一化方差
};
#endif // !_NormalizeInfo_

#endif