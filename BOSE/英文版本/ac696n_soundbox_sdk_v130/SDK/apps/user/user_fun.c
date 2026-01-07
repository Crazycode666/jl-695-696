#include "app_config.h"
#include "user_fun.h"
#include "string.h"
#include "app_action.h"
#include "asm/power/p33.h"
#include "asm/pwm_led.h"
#include "app_main.h"
#include "mic_effect.h"

#define USER_FILE_DEGUG
#ifdef USER_FILE_DEGUG
#define user_print(...) y_printf(__VA_ARGS__);
//#define user_print(...)  printf(__VA_ARGS__);
#else
#define user_print(...)
#endif

char music_dev_change_flag = 0; //设备更变标志
char is_need_play_dev_tone = 0; //设备提示音播放

u8 fm_mode_flag = 0;
u8 pa_had_mute_flag = 0;

/**************************************************************/
/*                         功放配置                             */
/**************************************************************/
static struct USER_PA_PARM pa = {
    .pa_type = PA_HIGH_WORK,
    .mode_type = PA_HIGH_WORK, //默认配置 D类的电平
    .port_mute = IO_PORTB_07,
    .port_abd = IO_PORTB_06,
    .fm_open_pu = 0,            //FM模式MUTE拉高阻//

    .lock = 0,
    .automute_cnt = 0,
};
// NO_CONFIG_PORT IO_PORTB_06
void pa_automute_reset(void)
{
    pa.automute_cnt = 0;

    if (pa.st == PA_MUTE)
    {
        pa_ctl(PA_UMUTE, 0);
    }
}
void pa_automute_deal(void)
{
    struct application *app;
    app = get_current_app();

    if (!(app && strcmp(app->name, APP_NAME_LINEIN)))
    {
        return;
    }
    if (pa.automute_cnt < 10)
    { //N *50MS
        pa.automute_cnt++;
        if (pa.automute_cnt == 10 && pa.st != PA_MUTE)
        {
            puts("auto_mute_pa\n");
            pa_ctl(PA_MUTE, 0);
        }
    }
}

//pa_ctl(PA_LOCK,PA_UMUTE);
//pa_ctl(PA_UNLOCK,0);
void pa_ctl(char cmd, char parm)
{
    
#ifndef EX_PA_EN
    return;
#endif
    switch (cmd)
    {
    case PA_IO_INIT:
        if (pa.port_mute != NO_CONFIG_PORT)
        {
            if (pa.pa_type == PA_HIGH_WORK)
            {
                gpio_set_pull_up(pa.port_mute, 0);
                gpio_set_pull_down(pa.port_mute, 0);
                gpio_set_direction(pa.port_mute, 0);
                gpio_set_output_value(pa.port_mute, 0); //mute
            }
            else if (pa.pa_type == PA_LOW_WORK)
            {
                gpio_set_pull_up(pa.port_mute, 0);
                gpio_set_pull_down(pa.port_mute, 0);
                gpio_set_direction(pa.port_mute, 0);
                gpio_set_output_value(pa.port_mute, 1); //mute
            }
            else
            {
                gpio_set_pull_up(pa.port_mute, 0);
                gpio_set_pull_down(pa.port_mute, 0);
                gpio_set_direction(pa.port_mute, 0);
                user_print("cmd unknow\n");
            }
        }
        if (pa.port_abd != NO_CONFIG_PORT)
        {
            if (pa.mode_type == PA_HIGH_WORK)
            {
                gpio_set_pull_up(pa.port_abd, 0);
                gpio_set_pull_down(pa.port_abd, 0);
                gpio_set_direction(pa.port_abd, 0);
                gpio_set_output_value(pa.port_abd, 1); //mute
            }
            else if (pa.mode_type == PA_LOW_WORK)
            {
                gpio_set_pull_up(pa.port_abd, 0);
                gpio_set_pull_down(pa.port_abd, 0);
                gpio_set_direction(pa.port_abd, 0);
                gpio_set_output_value(pa.port_abd, 0); //mute
            }
            else
            {
                gpio_set_pull_up(pa.port_abd, 0);
                gpio_set_pull_down(pa.port_abd, 0);
                gpio_set_direction(pa.port_abd, 0);
                user_print("cmd unknow\n");
            }
        }
        //sys_timer_add(NULL,pa_automute_deal,50);
        break;
    case PA_MUTE:
        if (parm != PA_LOCK)
        {
            pa.st = PA_MUTE;
            if (pa.lock) //??????
                break;
        }
#ifdef ENABLE_ECHO_FUN
        if (mic_effect_get_status())
        {
            break;
        }
#endif
        user_print(">>> pa mute <<<\n");
        pa_had_mute_flag = 1;
        if (pa.port_mute != NO_CONFIG_PORT)
        {
            if (pa.fm_open_pu == 1)
            {
                gpio_set_pull_up(pa.port_mute, 0);
                gpio_set_pull_down(pa.port_mute, 0);
                gpio_set_direction(pa.port_mute, 0);
            }
            if (pa.pa_type == PA_HIGH_WORK)
            {
                gpio_set_output_value(pa.port_mute, 0);
            }
            else if (pa.pa_type == PA_LOW_WORK)
            {
                gpio_set_output_value(pa.port_mute, 1);
            }
            else
            {
                user_print("cmd unknow\n");
            }
        }
        break;
    case PA_UMUTE:
        if (parm != PA_LOCK)
        {
            pa.st = PA_UMUTE;
            if (pa.lock) //不操作
                break;
        }
        user_print(">>> pa umute <<<\n");
        pa_had_mute_flag = 0;
        if (pa.port_mute != NO_CONFIG_PORT)
        {
            if ((pa.fm_open_pu == 1) && (fm_mode_flag == 1))
            {
                gpio_set_pull_up(pa.port_mute, 1);
                gpio_set_pull_down(pa.port_mute, 0);
                gpio_set_direction(pa.port_mute, 1);
                break;
            }
            if (pa.pa_type == PA_HIGH_WORK)
            {
                gpio_set_output_value(pa.port_mute, 1);
            }
            else if (pa.pa_type == PA_LOW_WORK)
            {
                gpio_set_output_value(pa.port_mute, 0);
            }
            else
            {
                user_print("cmd unknow\n");
            }
        }
        break;
    case PA_AB_CLASS:
        user_print(">>> pa AB class <<<\n");
        if (pa.port_abd != NO_CONFIG_PORT)
        {
            if (pa.mode_type == PA_HIGH_WORK)
            {
                gpio_set_output_value(pa.port_abd, 0);
            }
            else if (pa.mode_type == PA_LOW_WORK)
            {
                gpio_set_output_value(pa.port_abd, 1);
            }
            else
            {
                user_print("cmd unknow\n");
            }
        }
        fm_mode_flag = 1;
        break;
    case PA_D_CLASS:
        user_print(">>> pa D class <<<\n");
        if (pa.port_abd != NO_CONFIG_PORT)
        {
            if (pa.mode_type == PA_HIGH_WORK)
            {
                gpio_set_output_value(pa.port_abd, 1);
            }
            else if (pa.mode_type == PA_LOW_WORK)
            {
                gpio_set_output_value(pa.port_abd, 0);
            }
            else
            {
                user_print("cmd unknow\n");
            }
        }
        fm_mode_flag = 0;
        break;
    case PA_LOCK:
        pa.lock++;
        if (parm == PA_MUTE)
        {
            pa_ctl(PA_MUTE, PA_LOCK);
        }
        if (parm == PA_UMUTE)
        {
            pa_ctl(PA_UMUTE, PA_LOCK);
        }
        break;
    case PA_UNLOCK:
        if (pa.lock)
        {
            pa.lock--;
        }
        if (pa.lock == 0)
        {
            pa_ctl(pa.st, 0);
        }
        break;
    default:
        user_print("cmd unknow\n");
        break;
    }
}

u8 is_pa_mute(void)
{
    return pa_had_mute_flag;
}

void set_mute_after_power_off(void)
{
    gpio_set_pull_up(pa.port_mute, 0);
    gpio_set_pull_down(pa.port_mute, 0);
    gpio_set_direction(pa.port_mute, 0);
    if (pa.pa_type == PA_HIGH_WORK)
    {
        gpio_set_output_value(pa.port_mute, 0); //mute
    }
    else if (pa.pa_type == PA_LOW_WORK)
    {
        gpio_set_output_value(pa.port_mute, 1);
    }

    gpio_set_pull_up(pa.port_abd, 0);
    gpio_set_pull_down(pa.port_abd, 1);
    gpio_set_direction(pa.port_abd, 1);
}

void power_on_for_board(void)
{
    pa_ctl(PA_IO_INIT, 0);
    pa_ctl(PA_D_CLASS, 0);
}

/**************************************************************/
/*                         设备检测                            */
/**************************************************************/
/*
    耳机插入mute功放参考代码
    case USER_MSG_SYS_EARPHONE_STATUS:
        if(argv[0]){
            pa_ctl(PA_LOCK,PA_MUTE);
        } else {
            pa_ctl(PA_UNLOCK,0);
        }
*/
/*----------------------------------------------------------------------------*/
/*@brief   发布设备上下线消息
  @param    上下线消息
 */
/*----------------------------------------------------------------------------*/
void mic_event_notify(u8 arg)
{
    struct sys_event event = {0};
    event.arg = (void *)DEVICE_EVENT_FROM_MIC;
    event.type = SYS_DEVICE_EVENT;

    if (arg == DEVICE_EVENT_IN)
    {
        event.u.dev.event = DEVICE_EVENT_IN;
    }
    else if (arg == DEVICE_EVENT_OUT)
    {
        event.u.dev.event = DEVICE_EVENT_OUT;
    }
    else
    {
        return;
    }
    sys_event_notify(&event);
}

#if defined(USE_CMD_DET_MIC)
static struct ex_dev_opr ex_dev = {
    //设置
    .enable = 1,
    .port = IO_PORTC_04,     //IO_PORTC_04,            //检测IO
    .up = 1,                 // 检测IO上拉使能
    .down = 0,               // 检测IO下拉使能
    .ad_channel = AD_CH_PC4, //AD_CH_PC4,   // 检测IO是否使用AD检测
    .ad_vol = 995,           // AD检测时的阀值

    .scan_time = 50,
    .msg = 1,
    //状态
    .step = 0,
    .stu = 0, //1
    .online = false,
};
#else
static struct ex_dev_opr ex_dev = {
    //设置
    .enable = 1,
    .port = IO_PORTA_02,          //检测IO
    .up = 1,                      // 检测IO上拉使能
    .down = 0,                    // 检测IO下拉使能
    .ad_channel = NO_CONFIG_PORT, // 检测IO是否使用AD检测
    .ad_vol = 0,                  // AD检测时的阀值

    .scan_time = 50,
    .msg = 1,
    //状态
    .step = 0,
    .stu = 0, //1
    .online = false,
};
#endif

u8 is_ex_dev_online_flag = 0;
#ifdef USE_AD_DET_MIC
u8 ad_mic_in_flag = 0;
#endif

// dev online
u8 ex_dev_is_online(void *arg)
{
    struct ex_dev_opr *dev = (struct ex_dev_opr *)arg;
    if (dev != NULL)
    {
        return dev->online;
    }
    else
    {
        return false;
    }
}

void ex_dev_io_start(void *arg)
{
    struct ex_dev_opr *io = (struct ex_dev_opr *)arg;
    if (io->init)
    {
        return;
    }
    //printf("<<<io_start\n");
    io->init = 1;
#ifdef USE_AD_DET_MIC
    return;
#endif

    if (io->down)
    {
        gpio_set_pull_down(io->port, 1);
    }
    else
    {
        gpio_set_pull_down(io->port, 0);
    }
    if (io->up)
    {
        gpio_set_pull_up(io->port, 1);
    }
    else
    {
        gpio_set_pull_up(io->port, 0);
    }
    if (io->ad_channel == (u8)NO_CONFIG_PORT)
    {
        gpio_set_die(io->port, 1);
    }
    else
    {
#ifndef USE_CMD_DET_MIC
        adc_add_sample_ch(io->ad_channel);
#endif
        gpio_set_die(io->port, 0);
    }
    gpio_set_hd(io->port, 0);
    gpio_set_hd0(io->port, 0);
    gpio_direction_input(io->port);
}

void ex_dev_io_stop(void *arg)
{
    struct ex_dev_opr *io = (struct ex_dev_opr *)arg;
    if (!io->init)
    {
        return;
    }
    //printf("<<<io_stop\n");
    io->init = 0;
#ifdef USE_AD_DET_MIC
    return;
#endif

#ifndef USE_CMD_DET_MIC
    if (io->ad_channel != (u8)NO_CONFIG_PORT)
    {
        adc_remove_sample_ch(io->ad_channel);
    }
#endif
    gpio_direction_input(io->port);
    gpio_set_pull_up(io->port, 0);
    gpio_set_pull_down(io->port, 0);
    gpio_set_hd(io->port, 0);
    gpio_set_hd0(io->port, 0);
    gpio_set_die(io->port, 0);
}

static int ex_dev_check(void *arg, u8 cnt)
{
    struct ex_dev_opr *dev = (struct ex_dev_opr *)arg;
    u8 cur_stu;

    if (dev->ad_channel == (u8)NO_CONFIG_PORT)
    {
        cur_stu = gpio_read(dev->port) ? false : true;
    }
    else
    {
        cur_stu = adc_get_value(dev->ad_channel) > dev->ad_vol ? false : true;
        /* printf("<%d> ", adc_get_value(dev->ad_channel)); */
    }
#ifdef USE_AD_DET_MIC
    cur_stu = ad_mic_in_flag;
#else
    if (!dev->up)
    {
        cur_stu = !cur_stu;
    }
    //user_print("cur_stu :%d\n",cur_stu);
#endif

    if (cur_stu != dev->stu)
    {
        dev->stu = cur_stu;
        dev->cnt = 0;
        dev->active = 1;
    }
    else
    {
        dev->cnt++;
    }

    if (dev->cnt < cnt)
    {
        return DET_HOLD;
    }

    dev->active = 0;

    if ((dev->online) && (!dev->stu))
    {
        dev->online = false;
        is_ex_dev_online_flag = 0;
        user_print("<off line>\n");
        return DET_OFF;
    }
    else if ((!dev->online) && (dev->stu))
    {
        dev->online = true;
        is_ex_dev_online_flag = 1;
        user_print("<on line>\n");
        return DET_ON;
    }
    return DET_HOLD;
}

extern void adc_enter_occupy_mode(u32 ch);
extern void adc_exit_occupy_mode();
extern u32 adc_occupy_run();
extern u32 adc_get_occupy_value();
extern u8 sd_io_suspend(u8 sdx, u8 sd_io);
extern u8 sd_io_resume(u8 sdx, u8 sd_io);

int ex_dev_sample_detect(void *arg)
{
    struct ex_dev_opr *cmd_dev = (struct ex_dev_opr *)arg;
    ex_dev_io_start(cmd_dev);

    u8 cur_stu;
    u16 get_check_val;
    if (cmd_dev->ad_channel == (u8)NO_CONFIG_PORT)
    {
        cur_stu = gpio_read(cmd_dev->port) ? false : true;
        puts("NO_CONFIG_PORT\n");
    }
    else
    {
        adc_enter_occupy_mode(cmd_dev->ad_channel);
        if (adc_occupy_run())
        {
            get_check_val = adc_get_occupy_value();
            cur_stu = get_check_val > cmd_dev->ad_vol ? false : true;
            //printf("\n<%d>\n", get_check_val);
        }
        else
        {
            cur_stu = cmd_dev->stu;
        }
        adc_exit_occupy_mode();
    }
    /* putchar('A'+cur_stu); */
    /* putchar(cur_stu); */
    ex_dev_io_stop(cmd_dev);

    if (cur_stu == cmd_dev->stu)
    {
        cmd_dev->cnt = 0;
    }
    else
    {
        cmd_dev->cnt++;
        if (cmd_dev->cnt == 3)
        {
            cmd_dev->cnt = 0;
            cmd_dev->stu = cur_stu;
            if (cmd_dev->stu == true)
            {
                cmd_dev->online = true;
                return DET_ON;
            }
            else
            {
                cmd_dev->online = false;
                return DET_OFF;
            }
        }
    }

    return -1;
}

static void ex_dev_detect(void *arg)
{
    int res;
    struct ex_dev_opr *dev = arg;
#ifdef USE_CMD_DET_MIC
    if (sd_io_suspend(0, 0) == 0)
    {
        res = ex_dev_sample_detect(dev);
        sd_io_resume(0, 0);
    }
    else
    {
        return;
    }
#else
    if (dev->step == 0)
    {
        dev->step = 1;
        ex_dev_io_start(dev);
        sys_timer_modify(dev->timer, dev->scan_time);
        return;
    }

    res = ex_dev_check(dev, 3);
    if (!dev->active)
    {
        dev->step = 0;
        ex_dev_io_stop(dev);
        sys_timer_modify(dev->timer, 500);
    }
#endif

    if (dev->msg != 0)
    {
        if (res == DET_ON)
        {
            mic_event_notify(DEVICE_EVENT_IN);
        }
        else if (res == DET_OFF)
        {
            mic_event_notify(DEVICE_EVENT_OUT);
        }
    }
}
static char ex_dev_detect_init(void *arg)
{
    struct ex_dev_opr *ex_dev = (struct ex_dev_opr *)arg;
    if (ex_dev->enable)
    {
#ifdef USE_AD_DET_MIC
        ex_dev->timer = sys_timer_add(ex_dev, ex_dev_detect, ex_dev->scan_time);
#else
        if (ex_dev->port != (u8)NO_CONFIG_PORT)
        {
            ex_dev->timer = sys_timer_add(ex_dev, ex_dev_detect, ex_dev->scan_time);
        }
        else
        {
            ex_dev->online = true;
        }
#endif
    }
    return 0;
}

u8 is_ex_dev_online(void)
{
    return is_ex_dev_online_flag;
}

#if defined(USE_TIMER_FOR_NORMAL_FUN)
void noraml_timer_scan(void)
{
    gpio_set_pull_up(IO_PORTA_00, 0);
    gpio_set_pull_down(IO_PORTA_00, 0);
    gpio_set_direction(IO_PORTA_00, 0);
    gpio_set_output_value(IO_PORTA_00, 1);

    gpio_set_pull_up(IO_PORTB_07, 0);
    gpio_set_pull_down(IO_PORTB_07, 0);
    gpio_set_direction(IO_PORTB_07, 0);
    gpio_set_output_value(IO_PORTB_07, 1);
}
#endif

void mem_stats_printf(void *arg)
{
    printf("\n\t");
    printf("\n\t");
    extern void mem_stats(void);
    mem_stats();
    //内存使用情况:
    //Current free heap:当前剩余空间
    //mum ever free heapa:曾经剩余最少空间
    //physics memory size: 当前未使用的物理内存
    printf("\n\t");
    printf("\n\t");
}

void app_main_ready_for_board(void)
{
    int ret = 0;
#if defined(USE_AD_DET_MIC) || defined(USE_CMD_DET_MIC) || defined(USE_IO_DET_MIC)
    ex_dev_detect_init(&ex_dev);
#endif
}
