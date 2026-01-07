/*
 * @Author: KUN
 * @Date: 2020-07-01 10:26:51
 * @LastEditTime: 2020-07-01 10:31:30
 * @Description: file content
 */
#ifndef USER_FUN_H
#define USER_FUN_H
#include "system/includes.h"
// #include "user_fun_config.h"

// 功放
enum {
    //parm
    PA_IO_INIT = 0,
    PA_MUTE,
    PA_UMUTE,
    PA_AB_CLASS,
    PA_D_CLASS,
    PA_STAUTS_LOCK,
    PA_LOCK,
    PA_UNLOCK,

    //Attributes
    PA_HIGH_WORK,
    PA_LOW_WORK,

    PA_MAX = 0XFF,
};

struct USER_PA_PARM {
    char pa_type;
    char mode_type;
    char port_mute;
    char port_abd;
    char fm_open_pu;

    char lock;
    char st;
    char automute_cnt;
} ;

// 设备
typedef enum __DET_STATUS {
    DET_HOLD = 0,
    DET_OFF,
    DET_ON,
} DET_STATUS;

struct ex_dev_opr {
    u8 port;            //IO
    u8 init;            //当前IO 是否初始化
    u8 up : 1;          //上拉
    u8 down : 1;        //下拉
    u8 ad_channel;      //AD 通道
    u16 ad_vol;         //判断的AD值

    u8 enable;          //是否使能
    u8 cnt;
    u8 stu;
    u8 online;          //是否在线
    u8 active;
    u8 step;
    int msg;            //上下线发送的消息
    const int scan_time;// 扫描的时间
    int timer;
};

//var
extern char music_dev_change_flag;
extern char is_need_play_dev_tone;

//fun
void pa_ctl(char cmd,char parm); //功放控制
void pa_automute_reset(void);
u8 is_pa_mute(void);
void set_mute_after_power_off(void);
void power_on_for_board(void);
void app_main_ready_for_board(void);
void user_led_ctl(unsigned char cmd);
u8 is_ex_dev_online(void);

void noraml_timer_scan(void);

#endif
