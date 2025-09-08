/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     摄像头驱动文件调用
 @FileName :    hal_v4l2api.h
 @Version :     1.0
****************************************************/

#ifndef HAL_V4L2API_H
#define HAL_V4L2API_H

#ifdef PLAT_MP1A
#include "hal_mp1a_v4l2api.h"
#endif

#ifdef PLAT_MP1C
#include "hal_mp1a_v4l2api.h"
#endif

#ifdef PLAT_FS5P6818
#include "hal_mp1a_v4l2api.h"
#endif


#endif // HAL_V4L2API_H
