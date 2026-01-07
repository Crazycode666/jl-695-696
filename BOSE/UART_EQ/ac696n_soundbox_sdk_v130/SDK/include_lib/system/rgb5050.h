/*
 * @Author: KUN
 * @Date: 2020-07-01 10:26:51
 * @LastEditTime: 2020-07-01 10:31:30
 * @Description: file content
 */
#ifndef RGB_5050_H
#define RGB_5050_H
#include "system/includes.h"

typedef enum {
	ALL_OFF,

	W_ON_0,
	W_ON_1,
	W_ON_2,
	W_ON_3,
	W_ON_ALL,
	W_OFF,

	W_SW,

	R_ON,
	G_ON,
	B_ON,

	RG_ON,
	RB_ON,
	GB_ON,

	RGB_ON,

	AUTO_SW,

	RGB_AUDIO,
	RGB_AUDIO_2,
	RGB_AUDIO_3,//三色条频谱跳跃，顶部变色
	RGB_F_AUDIO,

	
	THREE_COLOR_ROUND_ROTATE,//三色圆环旋转
	THREE_COLOR_ROUND_ROTATE_2,//三色圆环双向旋转左3右3
	THREE_COLOR_ROUND_ROTATE_3,//三色圆环双向旋转左3右3左6右6左9右9
	MORE_COLOR_ROUND_ROTATE,//渐变色圆环旋转
	MORE_COLOR_ROUND_ROTATE_2,//渐变色圆环双向旋转左3右3
	THREE_COLOR_ROUND_ROTATE_AUDIO,//三色频谱旋转
	ONE_COLOR_ARC_ROTATE_AUDIO,//单色弧频谱旋转
	ONE_COLOR_ARC_ROUND_ROTATE,//单色圆弧旋转
	ONE_COLOR_ARC_JUMP_AUDIO,//单色弧频谱跳跃

	ARC_FLASH_TYPE_1,///按顺序
	
	R_SW,
	G_SW,
	B_SW,

	RGB_RUN,
};
void led_rgb_5050_mode_set(u8 led_mode);
void led_rgb_5050_next_mode();
void rgb_5050_init_and_start(void);
u8 led_rgb_5050_mode_get(void);
void mode_cnt_refresh(u8 num);

#define LED_R_INDEX    BIT(0)
#define LED_G_INDEX    BIT(1)
#define LED_B_INDEX    BIT(2)
#define LED_W_INDEX    BIT(3)

#define RGB_5050_PORT	IO_PORTB_02
#define rgb_oneline_data_out()   do{gpio_set_pull_down(RGB_5050_PORT, 0);gpio_set_pull_up(RGB_5050_PORT, 0);}while(0)
#define rgb_oneline_data_h()     do{gpio_direction_output(RGB_5050_PORT, 1);}while(0)
#define rgb_oneline_data_l()     do{gpio_direction_output(RGB_5050_PORT, 0);}while(0)

#endif
