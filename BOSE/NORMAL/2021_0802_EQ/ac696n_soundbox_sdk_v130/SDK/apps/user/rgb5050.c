#include "app_config.h"
#include "string.h"
#include "app_action.h"
#include "rgb5050.h"
#include "clock_cfg.h"
#include "audio_dec.h"

//	bt	40 nop----4us

#ifdef SUPPORT_RGB5050_FUN

#define RGB_5050_NUM 10

u8 led_rgb_oneline_scan_flag = 0;

u8 rgb_5050_display_buf[144] = {};
u8 rgb_5050_temp[3] = {0}; //G_R_B

u16 led_flash_cnt = 0;
u16 audio_off_time = 0;
u8 audio_on_off_mod = 0;
u8 rgbw_on_off_status = 0, rgbw_on_off_status1 = 0;
u8 rgbw_on_off_status2 = 0;

u16 rgb_time_cnt = 0;
u16 rgb_time_cnt2 = 0;
u16 light_on_cnt2 = 0;
u16 light_on_cnt3 = 0;

u32 dac_energy_value = 0;
u32 dac_energy_value_change1 = 0;
u8 dac_energy_lv = 0;

u8 rgb_5050_color_buf[RGB_5050_NUM] = {0}; //�Ƶ�ɫ���� 0:off 1:R 2:G 3:B 4:R-0.5B 5:0.5R-B 6:0.5G-B 7:G-0.5B 8:0.5R-G 9:R-0.5G
u8 rgb_5050_ctl_buf[RGB_5050_NUM] = {0};   //�����𻺴�0:��1:����2:ȫ��
u16 rgb_5050_round_cnt = 0;                //��Ȧת������
u16 rgb_5050_jump_cnt = 0;                 //��Ȧ��������
u8 rgb_5050_temp1 = 0;

u16 rgb_pwm_lv = 0;
u8 pwm_up_down = 0;

u8 RGB_MODE = ALL_OFF; //ALL_OFF;//RGB_AUDIO;

u8 mode_cnt = 0;

u8 test_cnt = 0;

void rgb_oneline_low_delay_0(void) AT(.common) //300ns
{
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
}

void rgb_oneline_high_delay_0(void) AT(.common) //900ns
{
    asm("nop");
}

void rgb_oneline_low_delay_1(void) AT(.common) //600ns
{
    asm("nop");
}

void rgb_oneline_high_delay_1(void) AT(.common) //600ns
{
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
    asm("nop");
}

void rgb_oneline_reset_delay(void) AT(.common) //200us
{
    for (u16 i = 0; i < 4000; i++)
    {
        asm("nop");
    }
}

void rgb_oneline_send_1BIT(void) AT(.common)
{
    rgb_oneline_data_h();
    rgb_oneline_high_delay_1();
    rgb_oneline_data_l();
    rgb_oneline_low_delay_1();
}

void rgb_oneline_send_0BIT(void) AT(.common)
{
    rgb_oneline_data_h();
    rgb_oneline_high_delay_0();
    rgb_oneline_data_l();
    rgb_oneline_low_delay_0();
}

void rgb_oneline_start(void) AT(.common)
{
    clock_add_set(DEC_APE_CLK);
    CPU_SR_ALLOC();
    OS_ENTER_CRITICAL();
    local_irq_disable();

    rgb_oneline_data_l();
    rgb_oneline_reset_delay();
}

void rgb_oneline_over(void) AT(.common)
{
    OS_EXIT_CRITICAL();
    local_irq_enable();
    clock_remove(AEC16K_ADV_CLK);
    rgb_oneline_data_h();
}

void rgb_oneline_sendbyte_io(u8 byte) AT(.common)
{

    if (byte & BIT(7))
    {
        rgb_oneline_send_1BIT();
    }
    else
    {
        rgb_oneline_send_0BIT();
    }
    if (byte & BIT(6))
    {
        rgb_oneline_send_1BIT();
    }
    else
    {
        rgb_oneline_send_0BIT();
    }
    if (byte & BIT(5))
    {
        rgb_oneline_send_1BIT();
    }
    else
    {
        rgb_oneline_send_0BIT();
    }
    if (byte & BIT(4))
    {
        rgb_oneline_send_1BIT();
    }
    else
    {
        rgb_oneline_send_0BIT();
    }
    if (byte & BIT(3))
    {
        rgb_oneline_send_1BIT();
    }
    else
    {
        rgb_oneline_send_0BIT();
    }
    if (byte & BIT(2))
    {
        rgb_oneline_send_1BIT();
    }
    else
    {
        rgb_oneline_send_0BIT();
    }
    if (byte & BIT(1))
    {
        rgb_oneline_send_1BIT();
    }
    else
    {
        rgb_oneline_send_0BIT();
    }
    if (byte & BIT(0))
    {
        rgb_oneline_send_1BIT();
    }
    else
    {
        rgb_oneline_send_0BIT();
    }
}

void led_rgb_oneline_dir(void) AT(.common)
{
    led_rgb_oneline_scan_flag = TRUE;

    rgb_oneline_start();
    for (int i = 0; i < RGB_5050_NUM * 3; i++)
    {
        clock_add_set(DEC_APE_CLK);
        rgb_oneline_sendbyte_io(rgb_5050_display_buf[i]);
    }
    rgb_oneline_over();
    led_rgb_oneline_scan_flag = FALSE;
}

void led_rgb_5050_buff_update()
{
    if (rgbw_on_off_status & LED_R_INDEX)
    {
        rgb_5050_temp[0] = 0xff;
    }
    else
    {
        rgb_5050_temp[0] = 0;
    }
    if (rgbw_on_off_status & LED_G_INDEX)
    {
        rgb_5050_temp[1] = 0xff;
    }
    else
    {
        rgb_5050_temp[1] = 0;
    }
    if (rgbw_on_off_status & LED_B_INDEX)
    {
        rgb_5050_temp[2] = 0xff;
    }
    else
    {
        rgb_5050_temp[2] = 0;
    }
    switch (RGB_MODE)
    {
    case W_ON_0:
    case W_ON_1:
    case W_ON_2:
    case W_ON_3:
    case W_ON_ALL:
    case W_OFF:
        for (int i = 0; i < RGB_5050_NUM; i++)
        {
            rgb_5050_display_buf[3 * i] = 0;
            rgb_5050_display_buf[3 * i + 1] = 0;
            rgb_5050_display_buf[3 * i + 2] = 0;
        }
        break;
    case R_SW:
        for (int i = 0; i < RGB_5050_NUM; i++)
        {
            rgb_5050_display_buf[3 * i] = 0;
            rgb_5050_display_buf[3 * i + 1] = rgb_pwm_lv;
            rgb_5050_display_buf[3 * i + 2] = 0;
        }
        break;
    case G_SW:
        for (int i = 0; i < RGB_5050_NUM; i++)
        {
            rgb_5050_display_buf[3 * i] = rgb_pwm_lv;
            rgb_5050_display_buf[3 * i + 1] = 0;
            rgb_5050_display_buf[3 * i + 2] = 0;
        }
        break;
    case B_SW:
        for (int i = 0; i < RGB_5050_NUM; i++)
        {
            rgb_5050_display_buf[3 * i] = 0;
            rgb_5050_display_buf[3 * i + 1] = 0;
            rgb_5050_display_buf[3 * i + 2] = rgb_pwm_lv;
        }
        break;
    case THREE_COLOR_ROUND_ROTATE:
    case THREE_COLOR_ROUND_ROTATE_2:
    case THREE_COLOR_ROUND_ROTATE_3:
        for (int i = 0; i < RGB_5050_NUM; i++)
        {
            if (rgb_5050_color_buf[i] == 1)
            {
                rgb_5050_display_buf[3 * i] = 0xff;
                rgb_5050_display_buf[3 * i + 1] = 0;
                rgb_5050_display_buf[3 * i + 2] = 0;
            }
            else if (rgb_5050_color_buf[i] == 2)
            {
                rgb_5050_display_buf[3 * i] = 0;
                rgb_5050_display_buf[3 * i + 1] = 0xff;
                rgb_5050_display_buf[3 * i + 2] = 0;
            }
            else if (rgb_5050_color_buf[i] == 3)
            {
                rgb_5050_display_buf[3 * i] = 0;
                rgb_5050_display_buf[3 * i + 1] = 0;
                rgb_5050_display_buf[3 * i + 2] = 0xff;
            }
            else
            {
                rgb_5050_display_buf[3 * i] = 0;
                rgb_5050_display_buf[3 * i + 1] = 0;
                rgb_5050_display_buf[3 * i + 2] = 0;
            }
        }
        break;
    case MORE_COLOR_ROUND_ROTATE:
    case MORE_COLOR_ROUND_ROTATE_2: //�Ƶ�ɫ���� 0:off 1:R 2:G 3:B 4:R-0.5B 5:0.5R-B 6:0.5G-B 7:G-0.5B 8:0.5R-G 9:R-0.5G
    case RGB_AUDIO_3:
        for (int i = 0; i < RGB_5050_NUM; i++)
        {
            if (rgb_5050_color_buf[i] == 1)
            {
                rgb_5050_display_buf[3 * i] = 0xff;
                rgb_5050_display_buf[3 * i + 1] = 0;
                rgb_5050_display_buf[3 * i + 2] = 0;
            }
            else if (rgb_5050_color_buf[i] == 2)
            {
                rgb_5050_display_buf[3 * i] = 0;
                rgb_5050_display_buf[3 * i + 1] = 0xff;
                rgb_5050_display_buf[3 * i + 2] = 0;
            }
            else if (rgb_5050_color_buf[i] == 3)
            {
                rgb_5050_display_buf[3 * i] = 0;
                rgb_5050_display_buf[3 * i + 1] = 0;
                rgb_5050_display_buf[3 * i + 2] = 0xff;
            }
            else if (rgb_5050_color_buf[i] == 4)
            {
                rgb_5050_display_buf[3 * i] = 0xff;
                rgb_5050_display_buf[3 * i + 1] = 0;
                rgb_5050_display_buf[3 * i + 2] = 0x7f;
            }
            else if (rgb_5050_color_buf[i] == 5)
            {
                rgb_5050_display_buf[3 * i] = 0x7f;
                rgb_5050_display_buf[3 * i + 1] = 0;
                rgb_5050_display_buf[3 * i + 2] = 0xff;
            }
            else if (rgb_5050_color_buf[i] == 6)
            {
                rgb_5050_display_buf[3 * i] = 0;
                rgb_5050_display_buf[3 * i + 1] = 0x7f;
                rgb_5050_display_buf[3 * i + 2] = 0xff;
            }
            else if (rgb_5050_color_buf[i] == 7)
            {
                rgb_5050_display_buf[3 * i] = 0;
                rgb_5050_display_buf[3 * i + 1] = 0xff;
                rgb_5050_display_buf[3 * i + 2] = 0x7f;
            }
            else if (rgb_5050_color_buf[i] == 8)
            {
                rgb_5050_display_buf[3 * i] = 0x7f;
                rgb_5050_display_buf[3 * i + 1] = 0;
                rgb_5050_display_buf[3 * i + 2] = 0xff;
            }
            else if (rgb_5050_color_buf[i] == 9)
            {
                rgb_5050_display_buf[3 * i] = 0xff;
                rgb_5050_display_buf[3 * i + 1] = 0;
                rgb_5050_display_buf[3 * i + 2] = 0x7f;
            }
            else
            {
                rgb_5050_display_buf[3 * i] = 0;
                rgb_5050_display_buf[3 * i + 1] = 0;
                rgb_5050_display_buf[3 * i + 2] = 0;
            }
        }
        break;
    case THREE_COLOR_ROUND_ROTATE_AUDIO:
        for (int i = 0; i < RGB_5050_NUM; i++)
        {
            if (rgb_5050_color_buf[i] == 1)
            {
                rgb_5050_display_buf[3 * i] = rgb_5050_temp[0];
                rgb_5050_display_buf[3 * i + 1] = 0;
                rgb_5050_display_buf[3 * i + 2] = 0;
            }
            else if (rgb_5050_color_buf[i] == 2)
            {
                rgb_5050_display_buf[3 * i] = 0;
                rgb_5050_display_buf[3 * i + 1] = rgb_5050_temp[1];
                rgb_5050_display_buf[3 * i + 2] = 0;
            }
            else if (rgb_5050_color_buf[i] == 3)
            {
                rgb_5050_display_buf[3 * i] = 0;
                rgb_5050_display_buf[3 * i + 1] = 0;
                rgb_5050_display_buf[3 * i + 2] = rgb_5050_temp[2];
            }
            else
            {
                rgb_5050_display_buf[3 * i] = 0;
                rgb_5050_display_buf[3 * i + 1] = 0;
                rgb_5050_display_buf[3 * i + 2] = 0;
            }
        }
        break;
    case ONE_COLOR_ARC_JUMP_AUDIO:
    case ONE_COLOR_ARC_ROTATE_AUDIO:
    case ONE_COLOR_ARC_ROUND_ROTATE:
        //printf("%d,%d,%d,%d,%d,%d,%d,%d,%d\n",rgb_5050_ctl_buf[0],rgb_5050_ctl_buf[1],rgb_5050_ctl_buf[2],rgb_5050_ctl_buf[3],rgb_5050_ctl_buf[4],rgb_5050_ctl_buf[5],rgb_5050_ctl_buf[6],rgb_5050_ctl_buf[7],rgb_5050_ctl_buf[8]);
        for (int i = 0; i < RGB_5050_NUM; i++)
        {
            if (rgb_5050_ctl_buf[i] == 1)
            {
                rgb_5050_display_buf[3 * i] = rgb_5050_temp[0] / 4;
                rgb_5050_display_buf[3 * i + 1] = rgb_5050_temp[1] / 4;
                rgb_5050_display_buf[3 * i + 2] = rgb_5050_temp[2] / 4;
            }
            else if (rgb_5050_ctl_buf[i] == 2)
            {
                rgb_5050_display_buf[3 * i] = rgb_5050_temp[0];
                rgb_5050_display_buf[3 * i + 1] = rgb_5050_temp[1];
                rgb_5050_display_buf[3 * i + 2] = rgb_5050_temp[2];
            }
            else
            {
                rgb_5050_display_buf[3 * i] = 0;
                rgb_5050_display_buf[3 * i + 1] = 0;
                rgb_5050_display_buf[3 * i + 2] = 0;
            }
        }
        break;
    default:
        for (int i = 0; i < RGB_5050_NUM; i++)
        {
            rgb_5050_display_buf[3 * i] = rgb_5050_temp[0];
            rgb_5050_display_buf[3 * i + 1] = rgb_5050_temp[1];
            rgb_5050_display_buf[3 * i + 2] = rgb_5050_temp[2];
        }
        break;
    }
    led_rgb_oneline_dir();
}

void led_rgb_5050_mode_set(u8 led_mode)
{
    RGB_MODE = led_mode;

    //RGB_MODE_INIT
    switch (RGB_MODE)
    {
    case R_SW:
    case G_SW:
    case B_SW:
        pwm_up_down = 0;
        rgb_pwm_lv = 0;
        break;
    case THREE_COLOR_ROUND_ROTATE_AUDIO:
    case THREE_COLOR_ROUND_ROTATE:
        rgb_5050_color_buf[0] = 1;
        rgb_5050_color_buf[1] = 1;
        rgb_5050_color_buf[2] = 1;
        rgb_5050_color_buf[3] = 2;
        rgb_5050_color_buf[4] = 2;
        rgb_5050_color_buf[5] = 2;
        rgb_5050_color_buf[6] = 3;
        rgb_5050_color_buf[7] = 3;
        rgb_5050_color_buf[8] = 3;
        rgb_5050_color_buf[9] = 3;
        break;
    case THREE_COLOR_ROUND_ROTATE_2:
    case THREE_COLOR_ROUND_ROTATE_3:
        rgb_5050_round_cnt = 0;
        rgb_5050_color_buf[0] = 1;
        rgb_5050_color_buf[1] = 1;
        rgb_5050_color_buf[2] = 1;
        rgb_5050_color_buf[3] = 2;
        rgb_5050_color_buf[4] = 2;
        rgb_5050_color_buf[5] = 2;
        rgb_5050_color_buf[6] = 3;
        rgb_5050_color_buf[7] = 3;
        rgb_5050_color_buf[8] = 3;
        rgb_5050_color_buf[9] = 3;
        break;
    case MORE_COLOR_ROUND_ROTATE: //�Ƶ�ɫ���� 0:off 1:R 2:G 3:B 4:R-0.5B 5:0.5R-B 6:0.5G-B 7:G-0.5B 8:0.5R-G 9:R-0.5G
        rgb_5050_round_cnt = 0;
        rgb_5050_color_buf[0] = 0;
        rgb_5050_color_buf[1] = 1;
        rgb_5050_color_buf[2] = 9;
        rgb_5050_color_buf[3] = 8;
        rgb_5050_color_buf[4] = 2;
        rgb_5050_color_buf[5] = 7;
        rgb_5050_color_buf[6] = 6;
        rgb_5050_color_buf[7] = 3;
        rgb_5050_color_buf[8] = 5;
        rgb_5050_color_buf[9] = 4;
        break;

    case MORE_COLOR_ROUND_ROTATE_2: //�Ƶ�ɫ���� 0:off 1:R 2:G 3:B 4:R-0.5B 5:0.5R-B 6:0.5G-B 7:G-0.5B 8:0.5R-G 9:R-0.5G
        rgb_5050_round_cnt = 0;
        rgb_5050_color_buf[0] = 1;
        rgb_5050_color_buf[1] = 1;
        rgb_5050_color_buf[2] = 9;
        rgb_5050_color_buf[3] = 8;
        rgb_5050_color_buf[4] = 2;
        rgb_5050_color_buf[5] = 7;
        rgb_5050_color_buf[6] = 6;
        rgb_5050_color_buf[7] = 3;
        rgb_5050_color_buf[8] = 5;
        rgb_5050_color_buf[9] = 4;
        break;
    case ONE_COLOR_ARC_ROUND_ROTATE:
        rgb_5050_ctl_buf[0] = 1;
        rgb_5050_ctl_buf[1] = 2;
        rgb_5050_ctl_buf[2] = 2;
        rgb_5050_ctl_buf[3] = 2;
        rgb_5050_ctl_buf[4] = 2;
        rgb_5050_ctl_buf[5] = 1;
        for (int i = 6; i < RGB_5050_NUM; i++)
        {
            rgb_5050_ctl_buf[i] = 0;
        }
        rgb_time_cnt2 = 0;
        rgb_5050_round_cnt = 0;
        led_flash_cnt = 0;
        rgbw_on_off_status = 1;
        rgbw_on_off_status2 = 2;
        break;
    case ONE_COLOR_ARC_ROTATE_AUDIO:
        rgb_5050_ctl_buf[0] = 1;
        rgb_5050_ctl_buf[1] = 2;
        rgb_5050_ctl_buf[2] = 2;
        rgb_5050_ctl_buf[3] = 1;
        for (int i = 4; i < RGB_5050_NUM; i++)
        {
            rgb_5050_ctl_buf[i] = 0;
        }
        rgb_time_cnt2 = 0;
        rgb_5050_round_cnt = 0;
        break;
    case ONE_COLOR_ARC_JUMP_AUDIO:
        rgb_time_cnt2 = 0;
        rgb_5050_jump_cnt = 0;
        rgb_5050_temp1 = 1;
        rgbw_on_off_status = LED_R_INDEX;
        break;
    }
}

void led_rgb_5050_next_mode(void)
{
    mode_cnt++;
    if (mode_cnt > 3)
        mode_cnt = 0;
    switch (mode_cnt)
    {
    case 0:
        led_rgb_5050_mode_set(ONE_COLOR_ARC_ROUND_ROTATE);
        break;
    case 1:
        led_rgb_5050_mode_set(ONE_COLOR_ARC_JUMP_AUDIO);
        break;
    case 2:
        led_rgb_5050_mode_set(MORE_COLOR_ROUND_ROTATE);
        break;
    case 3:
        led_rgb_5050_mode_set(THREE_COLOR_ROUND_ROTATE);
        break;
    }
    /*
    if(RGB_MODE < RGB_RUN){
    	RGB_MODE++;
    	led_rgb_5050_mode_set(RGB_MODE);
    }else{
    	RGB_MODE = ALL_OFF;
    	led_rgb_5050_mode_set(RGB_MODE);
    }
    */
    printf("RGB_MODE : %d\n", RGB_MODE);
}

void mode_cnt_refresh(u8 num)
{
    mode_cnt = num;
}

u8 led_rgb_5050_mode_get(void)
{
    return RGB_MODE;
}

void led_rgb_5050_scan(void)
{

    u8 temp;
    switch (RGB_MODE)
    {
    case ALL_OFF:
        rgbw_on_off_status = 0;
        break;
    case RGB_ON:
        rgbw_on_off_status = LED_R_INDEX | LED_G_INDEX | LED_B_INDEX;
        break;
    case RGB_RUN:
        led_flash_cnt++;
        if (led_flash_cnt > 50)
        {
            led_flash_cnt = 0;
            rgb_time_cnt2++;
            rgbw_on_off_status = rgbw_on_off_status2;
            if (rgb_time_cnt2 == 1)
            {
                rgbw_on_off_status2 = LED_G_INDEX;
            }
            else if (rgb_time_cnt2 == 2)
            {
                rgbw_on_off_status2 = LED_B_INDEX;
            }
            else if (rgb_time_cnt2 == 3)
            {
                rgbw_on_off_status2 = LED_R_INDEX | LED_G_INDEX;
            }
            else if (rgb_time_cnt2 == 4)
            {
                rgbw_on_off_status2 = LED_G_INDEX | LED_B_INDEX;
            }
            else if (rgb_time_cnt2 == 5)
            {
                rgbw_on_off_status2 = LED_R_INDEX | LED_B_INDEX;
            }
            else if (rgb_time_cnt2 == 6)
            {
                rgbw_on_off_status2 = LED_R_INDEX | LED_G_INDEX | LED_B_INDEX;
            }
            else
            {
                rgb_time_cnt2 = 0;
                rgbw_on_off_status2 = LED_R_INDEX;
            }
        }
        break;
    case R_ON:
        rgbw_on_off_status = LED_R_INDEX;
        break;
    case G_ON:
        rgbw_on_off_status = LED_G_INDEX;
        break;
    case B_ON:
        rgbw_on_off_status = LED_B_INDEX;
        break;

    case R_SW:
    case G_SW:
    case B_SW:
        if (pwm_up_down)
        {
            if (rgb_pwm_lv < 0xff - 2)
            {
                rgb_pwm_lv += 2;
            }
            else
            {
                pwm_up_down = 0;
                rgb_pwm_lv -= 2;
            }
        }
        else
        {
            if (rgb_pwm_lv > 2)
            {
                rgb_pwm_lv -= 2;
            }
            else
            {
                pwm_up_down = 1;
                rgb_pwm_lv += 2;
            }
        }
        break;

    case RGB_AUDIO:
        //puts("RGB_RUN_IN_AUDIO\n");
        dac_energy_value = dac_energy_value_get();

        if ((dac_energy_value < 200) || (is_pa_mute()))
        {
            if ((audio_off_time++ > 50) && audio_on_off_mod)
            {
                audio_on_off_mod = 0;
            }
        }
        else
        {
            audio_off_time = 0;
            audio_on_off_mod = 1;
            led_flash_cnt = 0;
            rgb_time_cnt2 = 0;
        }

        if (audio_on_off_mod == 0)
        {
            rgbw_on_off_status = rgbw_on_off_status2;
            led_flash_cnt++;
            if (led_flash_cnt > 50)
            {
                led_flash_cnt = 0;
                rgb_time_cnt2++;
                if (rgb_time_cnt2 == 1)
                {
                    rgbw_on_off_status2 = LED_G_INDEX;
                }
                else if (rgb_time_cnt2 == 2)
                {
                    rgbw_on_off_status2 = LED_B_INDEX;
                }
                else if (rgb_time_cnt2 == 3)
                {
                    rgbw_on_off_status2 = LED_R_INDEX | LED_G_INDEX;
                }
                else if (rgb_time_cnt2 == 4)
                {
                    rgbw_on_off_status2 = LED_G_INDEX | LED_B_INDEX;
                }
                else if (rgb_time_cnt2 == 5)
                {
                    rgbw_on_off_status2 = LED_R_INDEX | LED_B_INDEX;
                }
                else if (rgb_time_cnt2 == 6)
                {
                    rgbw_on_off_status2 = LED_R_INDEX | LED_G_INDEX | LED_B_INDEX;
                }
                else
                {
                    rgb_time_cnt2 = 0;
                    rgbw_on_off_status2 = LED_R_INDEX;
                }
            }
        }
        else
        {
            if (light_on_cnt2 < 3)
            {
                light_on_cnt2++;
            }
            else
            {
                light_on_cnt2 = 0;
                dac_energy_value_change1 = dac_energy_value % 2;
                if (rgb_time_cnt == 1)
                {
                    rgb_time_cnt = 26;
                    rgbw_on_off_status1 = rgbw_on_off_status;
                }
                if (dac_energy_value_change1)
                {
                    rgbw_on_off_status = rgbw_on_off_status1;
                    rgb_time_cnt++;
                    if (rgb_time_cnt > 30)
                    {
                        rgb_time_cnt = 2;
                        if (1 == rgbw_on_off_status1)
                            rgbw_on_off_status1 = LED_G_INDEX;
                        else if (2 == rgbw_on_off_status1)
                            rgbw_on_off_status1 = LED_B_INDEX;
                        else if (4 == rgbw_on_off_status1)
                            rgbw_on_off_status1 = LED_R_INDEX | LED_G_INDEX;
                        else if (3 == rgbw_on_off_status1)
                            rgbw_on_off_status1 = LED_G_INDEX | LED_B_INDEX;
                        else if (5 == rgbw_on_off_status1)
                            rgbw_on_off_status1 = LED_R_INDEX | LED_B_INDEX;
                        else if (6 == rgbw_on_off_status1)
                            rgbw_on_off_status1 = LED_R_INDEX | LED_G_INDEX | LED_B_INDEX;
                        else
                            rgbw_on_off_status1 = 1;
                    }
                }
                else
                {
                    rgbw_on_off_status = 0;
                }
            }
        }
        break;
    case RGB_F_AUDIO:
        dac_energy_value = dac_energy_value_get();

        if ((dac_energy_value < 200) || (is_pa_mute()))
        {
            if ((audio_off_time++ > 50) && audio_on_off_mod)
            {
                audio_on_off_mod = 0;
            }
        }
        else
        {
            audio_off_time = 0;
            audio_on_off_mod = 1;
            led_flash_cnt = 0;
            rgb_time_cnt2 = 0;
        }

        if (audio_on_off_mod == 0)
        {
            rgbw_on_off_status = rgbw_on_off_status2;
            led_flash_cnt++;
            if (led_flash_cnt > 50)
            {
                led_flash_cnt = 0;
                rgb_time_cnt2++;
                if (rgb_time_cnt2 == 1)
                {
                    rgbw_on_off_status2 = LED_G_INDEX;
                }
                else if (rgb_time_cnt2 == 2)
                {
                    rgbw_on_off_status2 = LED_B_INDEX;
                }
                else if (rgb_time_cnt2 == 3)
                {
                    rgbw_on_off_status2 = LED_R_INDEX | LED_G_INDEX;
                }
                else if (rgb_time_cnt2 == 4)
                {
                    rgbw_on_off_status2 = LED_G_INDEX | LED_B_INDEX;
                }
                else if (rgb_time_cnt2 == 5)
                {
                    rgbw_on_off_status2 = LED_R_INDEX | LED_B_INDEX;
                }
                else if (rgb_time_cnt2 == 6)
                {
                    rgbw_on_off_status2 = LED_R_INDEX | LED_G_INDEX | LED_B_INDEX;
                }
                else
                {
                    rgb_time_cnt2 = 0;
                    rgbw_on_off_status2 = LED_R_INDEX;
                }
            }
        }
        else
        {
            if (light_on_cnt2 < 10)
            {
                light_on_cnt2++;
            }
            else
            {
                light_on_cnt2 = 0;
                dac_energy_value_change1 = dac_energy_value % 4;
                rgbw_on_off_status = rgbw_on_off_status1;
                switch (dac_energy_value_change1)
                {
                case 0:
                    rgbw_on_off_status1 = 0;
                    break;
                case 1:
                    rgbw_on_off_status1 = LED_B_INDEX;
                    break;
                case 2:
                    rgbw_on_off_status1 = LED_G_INDEX | LED_B_INDEX;
                    break;
                case 3:
                    rgbw_on_off_status1 = LED_R_INDEX | LED_G_INDEX | LED_B_INDEX;
                    break;
                default:
                    break;
                }
            }
        }
        break;
    case RGB_AUDIO_2:
        //puts("RGB_RUN_IN_AUDIO\n");
        dac_energy_value = dac_energy_value_get();

        if ((dac_energy_value < 200) || (is_pa_mute()))
        {
            if ((audio_off_time++ > 50) && audio_on_off_mod)
            {
                audio_on_off_mod = 0;
            }
        }
        else
        {
            audio_off_time = 0;
            audio_on_off_mod = 1;
            led_flash_cnt = 0;
            rgb_time_cnt2 = 0;
        }

        if (audio_on_off_mod == 0)
        {
            rgbw_on_off_status = rgbw_on_off_status2;
            led_flash_cnt++;
            if (led_flash_cnt > 50)
            {
                led_flash_cnt = 0;
                rgb_time_cnt2++;
                if (rgb_time_cnt2 == 1)
                {
                    rgbw_on_off_status2 = LED_G_INDEX;
                }
                else if (rgb_time_cnt2 == 2)
                {
                    rgbw_on_off_status2 = LED_B_INDEX;
                }
                else if (rgb_time_cnt2 == 3)
                {
                    rgbw_on_off_status2 = LED_R_INDEX | LED_G_INDEX | LED_B_INDEX;
                }
                else
                {
                    rgb_time_cnt2 = 0;
                    rgbw_on_off_status2 = LED_R_INDEX;
                }
            }
        }
        else
        {
            if (light_on_cnt2 < 3)
            {
                light_on_cnt2++;
            }
            else
            {
                light_on_cnt2 = 0;
                dac_energy_value_change1 = dac_energy_value % 2;
                if (rgb_time_cnt == 1)
                {
                    rgb_time_cnt = 26;
                    rgbw_on_off_status1 = rgbw_on_off_status;
                }
                if (dac_energy_value_change1)
                {
                    rgbw_on_off_status = rgbw_on_off_status1;
                    rgb_time_cnt++;
                    if (rgb_time_cnt > 30)
                    {
                        rgb_time_cnt = 2;
                        if (1 == rgbw_on_off_status1)
                            rgbw_on_off_status1 = LED_G_INDEX;
                        else if (2 == rgbw_on_off_status1)
                            rgbw_on_off_status1 = LED_B_INDEX;
                        else if (4 == rgbw_on_off_status1)
                            rgbw_on_off_status1 = LED_R_INDEX | LED_G_INDEX | LED_B_INDEX;
                        else
                            rgbw_on_off_status1 = 1;
                    }
                }
                else
                {
                    rgbw_on_off_status = 0;
                }
            }
        }
        break;

    case RGB_AUDIO_3:
        //puts("RGB_RUN_IN_AUDIO\n");
        dac_energy_value = dac_energy_value_get();

        if ((dac_energy_value < 200) || (is_pa_mute()))
        {
            if ((audio_off_time++ > 50) && audio_on_off_mod)
            {
                audio_on_off_mod = 0;
            }
        }
        else
        {
            audio_off_time = 0;
            audio_on_off_mod = 1;
            led_flash_cnt = 0;
            rgb_time_cnt2 = 0;
        }

        if (audio_on_off_mod == 0)
        {
            rgb_5050_color_buf[0] = rgb_time_cnt2;
            rgb_5050_color_buf[1] = rgb_time_cnt2;
            rgb_5050_color_buf[2] = rgb_time_cnt2;
            rgb_5050_color_buf[3] = rgb_time_cnt2;
            rgb_5050_color_buf[4] = rgb_time_cnt2;
            rgb_5050_color_buf[5] = rgb_time_cnt2;
            rgb_5050_color_buf[6] = rgb_time_cnt2;
            rgb_5050_color_buf[7] = rgb_time_cnt2;
            rgb_5050_color_buf[8] = rgb_time_cnt2;
            rgb_5050_color_buf[9] = rgb_time_cnt2;
            led_flash_cnt++;
            if (led_flash_cnt > 150)
            {
                led_flash_cnt = 0;
                rgb_time_cnt2++;
                if (rgb_time_cnt2 > 9)
                {
                    rgb_time_cnt2 = 1;
                }
            }
        }
        else
        {
            if (light_on_cnt2 < 5)
            {
                light_on_cnt2++;
            }
            else
            {
                light_on_cnt2 = 0;
                rgb_5050_color_buf[0] = 0;
                rgb_5050_color_buf[1] = 0;
                rgb_5050_color_buf[2] = 0;
                rgb_5050_color_buf[3] = 0;
                rgb_5050_color_buf[4] = 0;
                rgb_5050_color_buf[5] = 0;
                rgb_5050_color_buf[6] = 0;
                rgb_5050_color_buf[7] = 0;
                rgb_5050_color_buf[8] = 0;
                rgb_5050_color_buf[9] = 0;
                dac_energy_lv = app_audio_get_volume(APP_AUDIO_STATE_MUSIC) / 3;
                //printf("dac_energy_lv = %d\n",dac_energy_lv);
                dac_energy_value_change1 = dac_energy_value % dac_energy_lv; //�������ı�������Χ
                switch (dac_energy_value_change1)
                {
                case 9:
                    rgb_5050_color_buf[7] = 3;
                case 8:
                    rgb_5050_color_buf[6] = 3;
                case 7:
                    rgb_5050_color_buf[5] = 3;
                case 6:
                    rgb_5050_color_buf[4] = 2;
                case 5:
                    rgb_5050_color_buf[3] = 2;
                case 4:
                    rgb_5050_color_buf[2] = 2;
                case 3:
                    rgb_5050_color_buf[1] = 1;
                case 2:
                    rgb_5050_color_buf[0] = 1;
                case 1:
                    rgb_5050_color_buf[9] = 1;
                    break;
                case 0:
                    break;
                }
            }
        }
        break;

    case THREE_COLOR_ROUND_ROTATE:
        led_flash_cnt++;
        if (led_flash_cnt > 40)
        {
            led_flash_cnt = 0;
            temp = rgb_5050_color_buf[0];
            for (int i = 0; i < RGB_5050_NUM - 1; i++)
            {

                rgb_5050_color_buf[i] = rgb_5050_color_buf[i + 1];
            }
            rgb_5050_color_buf[RGB_5050_NUM - 1] = temp;
        }
        break;
    case THREE_COLOR_ROUND_ROTATE_2:
        led_flash_cnt++;
        if (led_flash_cnt > 8)
        {
            led_flash_cnt = 0;
            rgb_5050_round_cnt++;
            if (rgb_5050_round_cnt < 30)
            {
                temp = rgb_5050_color_buf[0];
                for (int i = 0; i < RGB_5050_NUM - 1; i++)
                {

                    rgb_5050_color_buf[i] = rgb_5050_color_buf[i + 1];
                }
                rgb_5050_color_buf[RGB_5050_NUM - 1] = temp;
            }
            else if (rgb_5050_round_cnt < 60)
            {
                temp = rgb_5050_color_buf[RGB_5050_NUM - 1];
                for (int i = RGB_5050_NUM - 1; i > 0; i--)
                {

                    rgb_5050_color_buf[i] = rgb_5050_color_buf[i - 1];
                }
                rgb_5050_color_buf[0] = temp;
            }
            else
            {
                rgb_5050_round_cnt = 0;
            }
        }
        break;
    case THREE_COLOR_ROUND_ROTATE_3:
        led_flash_cnt++;
        if (led_flash_cnt > 10)
        {
            led_flash_cnt = 0;
            rgb_5050_round_cnt++;
            if (rgb_5050_round_cnt < 30)
            {
                temp = rgb_5050_color_buf[0];
                for (int i = 0; i < RGB_5050_NUM - 1; i++)
                {
                    rgb_5050_color_buf[i] = rgb_5050_color_buf[i + 1];
                }
                rgb_5050_color_buf[RGB_5050_NUM - 1] = temp;
            }
            else if (rgb_5050_round_cnt < 60)
            {
                temp = rgb_5050_color_buf[RGB_5050_NUM - 1];
                for (int i = RGB_5050_NUM - 1; i > 0; i--)
                {
                    rgb_5050_color_buf[i] = rgb_5050_color_buf[i - 1];
                }
                rgb_5050_color_buf[0] = temp;
            }
            else if (rgb_5050_round_cnt < 120)
            {
                temp = rgb_5050_color_buf[0];
                for (int i = 0; i < RGB_5050_NUM - 1; i++)
                {
                    rgb_5050_color_buf[i] = rgb_5050_color_buf[i + 1];
                }
                rgb_5050_color_buf[RGB_5050_NUM - 1] = temp;
            }
            else if (rgb_5050_round_cnt < 180)
            {
                temp = rgb_5050_color_buf[RGB_5050_NUM - 1];
                for (int i = RGB_5050_NUM - 1; i > 0; i--)
                {
                    rgb_5050_color_buf[i] = rgb_5050_color_buf[i - 1];
                }
                rgb_5050_color_buf[0] = temp;
            }
            else if (rgb_5050_round_cnt < 270)
            {
                temp = rgb_5050_color_buf[0];
                for (int i = 0; i < RGB_5050_NUM - 1; i++)
                {
                    rgb_5050_color_buf[i] = rgb_5050_color_buf[i + 1];
                }
                rgb_5050_color_buf[RGB_5050_NUM - 1] = temp;
            }
            else if (rgb_5050_round_cnt < 360)
            {
                temp = rgb_5050_color_buf[RGB_5050_NUM - 1];
                for (int i = RGB_5050_NUM - 1; i > 0; i--)
                {
                    rgb_5050_color_buf[i] = rgb_5050_color_buf[i - 1];
                }
                rgb_5050_color_buf[0] = temp;
            }
            else
            {
                rgb_5050_round_cnt = 0;
            }
        }
        break;
    case MORE_COLOR_ROUND_ROTATE:
        led_flash_cnt++;
        if (led_flash_cnt > 6)
        {
            led_flash_cnt = 0;
            temp = rgb_5050_color_buf[0];
            for (u8 i = 0; i < RGB_5050_NUM - 1; i++)
            {
                rgb_5050_color_buf[i] = rgb_5050_color_buf[i + 1];
            }
            rgb_5050_color_buf[RGB_5050_NUM - 1] = temp;
        }
        break;
    case MORE_COLOR_ROUND_ROTATE_2:
        led_flash_cnt++;
        if (led_flash_cnt > 6)
        {
            led_flash_cnt = 0;
            rgb_5050_round_cnt++;
            if (rgb_5050_round_cnt < 30)
            {
                temp = rgb_5050_color_buf[0];
                for (int i = 0; i < RGB_5050_NUM - 1; i++)
                {

                    rgb_5050_color_buf[i] = rgb_5050_color_buf[i + 1];
                }
                rgb_5050_color_buf[RGB_5050_NUM - 1] = temp;
            }
            else if (rgb_5050_round_cnt < 60)
            {
                temp = rgb_5050_color_buf[9];
                for (int i = RGB_5050_NUM - 1; i > 0; i--)
                {

                    rgb_5050_color_buf[i] = rgb_5050_color_buf[i - 1];
                }
                rgb_5050_color_buf[0] = temp;
            }
            else
            {
                rgb_5050_round_cnt = 0;
            }
        }
        break;
    case THREE_COLOR_ROUND_ROTATE_AUDIO:
        dac_energy_value = dac_energy_value_get();

        if ((dac_energy_value < 200) || (is_pa_mute()))
        {
            if ((audio_off_time++ > 50) && audio_on_off_mod)
            {
                audio_on_off_mod = 0;
            }
        }
        else
        {
            audio_off_time = 0;
            audio_on_off_mod = 1;
            rgb_time_cnt2 = 0;
        }
        //��ת
        if (audio_on_off_mod == 0)
        {
            led_flash_cnt++;
        }
        else
        {
            if (light_on_cnt2 < 3)
            {
                light_on_cnt2++;
                led_flash_cnt++;
            }
            else
            {
                light_on_cnt2 = 0;
                dac_energy_value_change1 = dac_energy_value % 2;
                if (dac_energy_value_change1)
                {
                    led_flash_cnt += 10;
                }
                else
                {
                    led_flash_cnt++;
                }
            }
        }
        if (led_flash_cnt > 15)
        {
            led_flash_cnt = 0;
            temp = rgb_5050_color_buf[0];
            for (int i = 0; i < RGB_5050_NUM - 1; i++)
            {

                rgb_5050_color_buf[i] = rgb_5050_color_buf[i + 1];
            }
            rgb_5050_color_buf[RGB_5050_NUM - 1] = temp;
        }
        //��ɫ
        if (audio_on_off_mod == 0)
        {
            rgbw_on_off_status = LED_R_INDEX | LED_G_INDEX | LED_B_INDEX;
        }
        else
        {
            if (light_on_cnt3 < 3)
            {
                light_on_cnt3++;
            }
            else
            {
                light_on_cnt3 = 0;
                dac_energy_value_change1 = dac_energy_value % 2;
                if (dac_energy_value_change1)
                {
                    rgbw_on_off_status = LED_R_INDEX | LED_G_INDEX | LED_B_INDEX;
                }
                else
                {
                    rgbw_on_off_status = 0;
                }
            }
        }
        break;
    case ONE_COLOR_ARC_ROUND_ROTATE:
        led_flash_cnt++;

        if (led_flash_cnt > 60)
        {
            led_flash_cnt = 0;
            temp = rgb_5050_ctl_buf[0];
            for (int i = 0; i < RGB_5050_NUM - 1; i++)
            {

                rgb_5050_ctl_buf[i] = rgb_5050_ctl_buf[i + 1];
            }
            rgb_5050_ctl_buf[RGB_5050_NUM - 1] = temp;

            rgb_5050_round_cnt++;
            if (rgb_5050_round_cnt == RGB_5050_NUM)
            {
                rgb_5050_round_cnt = 0;
                rgbw_on_off_status = rgbw_on_off_status2;
                rgb_time_cnt2++;
                if (rgb_time_cnt2 == 1)
                {
                    rgbw_on_off_status2 = LED_G_INDEX;
                }
                else if (rgb_time_cnt2 == 2)
                {
                    rgbw_on_off_status2 = LED_B_INDEX;
                }
                else if (rgb_time_cnt2 == 3)
                {
                    rgbw_on_off_status2 = LED_R_INDEX | LED_G_INDEX;
                }
                else if (rgb_time_cnt2 == 4)
                {
                    rgbw_on_off_status2 = LED_G_INDEX | LED_B_INDEX;
                }
                else if (rgb_time_cnt2 == 5)
                {
                    rgbw_on_off_status2 = LED_R_INDEX | LED_B_INDEX;
                }
                else if (rgb_time_cnt2 == 6)
                {
                    rgbw_on_off_status2 = LED_R_INDEX | LED_G_INDEX | LED_B_INDEX;
                }
                else
                {
                    rgb_time_cnt2 = 0;
                    rgbw_on_off_status2 = LED_R_INDEX;
                }
            }
        }
        break;
    case ONE_COLOR_ARC_ROTATE_AUDIO:
        dac_energy_value = dac_energy_value_get();

        if ((dac_energy_value < 200) || (is_pa_mute()))
        {
            if ((audio_off_time++ > 50) && audio_on_off_mod)
            {
                audio_on_off_mod = 0;
            }
        }
        else
        {
            audio_on_off_mod = 1;
        }

        if (audio_on_off_mod == 0)
        {
            led_flash_cnt++;
        }
        else
        {
            if (light_on_cnt2 < 3)
            {
                light_on_cnt2++;
            }
            else
            {
                dac_energy_value_change1 = dac_energy_value % 2;
                light_on_cnt2 = 0;
                if (dac_energy_value_change1)
                {
                    led_flash_cnt++;
                }
                else
                {
                    led_flash_cnt += 25;
                }
            }
        }

        if (led_flash_cnt > 20)
        {
            led_flash_cnt = 0;
            temp = rgb_5050_ctl_buf[0];
            for (int i = 0; i < RGB_5050_NUM - 1; i++)
            {

                rgb_5050_ctl_buf[i] = rgb_5050_ctl_buf[i + 1];
            }
            rgb_5050_ctl_buf[RGB_5050_NUM - 1] = temp;

            rgb_5050_round_cnt++;
            if (rgb_5050_round_cnt == RGB_5050_NUM)
            {
                rgb_5050_round_cnt = 0;
                rgbw_on_off_status = rgbw_on_off_status2;
                rgb_time_cnt2++;
                if (rgb_time_cnt2 == 1)
                {
                    rgbw_on_off_status2 = LED_G_INDEX;
                }
                else if (rgb_time_cnt2 == 2)
                {
                    rgbw_on_off_status2 = LED_B_INDEX;
                }
                else if (rgb_time_cnt2 == 3)
                {
                    rgbw_on_off_status2 = LED_R_INDEX | LED_G_INDEX;
                }
                else if (rgb_time_cnt2 == 4)
                {
                    rgbw_on_off_status2 = LED_G_INDEX | LED_B_INDEX;
                }
                else if (rgb_time_cnt2 == 5)
                {
                    rgbw_on_off_status2 = LED_R_INDEX | LED_B_INDEX;
                }
                else if (rgb_time_cnt2 == 6)
                {
                    rgbw_on_off_status2 = LED_R_INDEX | LED_G_INDEX | LED_B_INDEX;
                }
                else
                {
                    rgb_time_cnt2 = 0;
                    rgbw_on_off_status2 = LED_R_INDEX;
                }
            }
        }
        break;
    case ONE_COLOR_ARC_JUMP_AUDIO:
        dac_energy_value = dac_energy_value_get();
        printf("dac_energy_value = %d\n", dac_energy_value);
        if ((dac_energy_value < 200) || (is_pa_mute()))
        {
            if ((audio_off_time++ > 50) && audio_on_off_mod)
            {
                audio_on_off_mod = 0;
            }
        }
        else
        {
            audio_on_off_mod = 1;
        }

        if (audio_on_off_mod == 0)
        {
            rgb_5050_temp1 = 1; //0:0��1:1��2:2��3:3��4:4��5:5��6
        }
        else
        {
            if (light_on_cnt2 < 12)
            {
                light_on_cnt2++;
            }
            else
            {
                light_on_cnt2 = 0;
                //printf("dac_energy_value = %d\n",dac_energy_value);
                dac_energy_value_change1 = dac_energy_value / 100;
                if (dac_energy_value_change1 < 6)
                {
                    rgb_5050_temp1 = 1;
                }
                else if (dac_energy_value_change1 < 12)
                {
                    rgb_5050_temp1 = 2;
                }
                else if (dac_energy_value_change1 < 20)
                {
                    rgb_5050_temp1 = 3;
                }
                else if (dac_energy_value_change1 < 35)
                {
                    rgb_5050_temp1 = 4;
                }
                else if (dac_energy_value_change1 < 50)
                {
                    rgb_5050_temp1 = 5;
                }
                else
                {
                    rgb_5050_temp1 = 6;
                }
            }
        }
        //rgb_5050_temp1 = 3;
        if (light_on_cnt2 % 6 == 0)
        {
            if (test_cnt > rgb_5050_temp1)
            {
                test_cnt--;
            }
            else if (test_cnt < rgb_5050_temp1)
            {
                test_cnt++;
            }
        }
        switch (test_cnt) //switch(rgb_5050_temp1)
        {
        case 0:
            break;
        case 1:
            rgb_5050_ctl_buf[0] = 0;
            rgb_5050_ctl_buf[1] = 0;
            rgb_5050_ctl_buf[2] = 0;
            rgb_5050_ctl_buf[3] = 0;
            rgb_5050_ctl_buf[4] = 0;
            rgb_5050_ctl_buf[5] = 0;
            rgb_5050_ctl_buf[6] = 0;
            rgb_5050_ctl_buf[7] = 0;
            rgb_5050_ctl_buf[8] = 0;
            rgb_5050_ctl_buf[9] = 2;
            break;
        case 2:
            rgb_5050_ctl_buf[0] = 1;
            rgb_5050_ctl_buf[1] = 0;
            rgb_5050_ctl_buf[2] = 0;
            rgb_5050_ctl_buf[3] = 0;
            rgb_5050_ctl_buf[4] = 0;
            rgb_5050_ctl_buf[5] = 0;
            rgb_5050_ctl_buf[6] = 0;
            rgb_5050_ctl_buf[7] = 0;
            rgb_5050_ctl_buf[8] = 1;
            rgb_5050_ctl_buf[9] = 2;
            break;
        case 3:
            rgb_5050_ctl_buf[0] = 2;
            rgb_5050_ctl_buf[1] = 1;
            rgb_5050_ctl_buf[2] = 0;
            rgb_5050_ctl_buf[3] = 0;
            rgb_5050_ctl_buf[4] = 0;
            rgb_5050_ctl_buf[5] = 0;
            rgb_5050_ctl_buf[6] = 0;
            rgb_5050_ctl_buf[7] = 1;
            rgb_5050_ctl_buf[8] = 2;
            rgb_5050_ctl_buf[9] = 2;
            break;
        case 4:
            rgb_5050_ctl_buf[0] = 2;
            rgb_5050_ctl_buf[1] = 2;
            rgb_5050_ctl_buf[2] = 1;
            rgb_5050_ctl_buf[3] = 0;
            rgb_5050_ctl_buf[4] = 0;
            rgb_5050_ctl_buf[5] = 0;
            rgb_5050_ctl_buf[6] = 1;
            rgb_5050_ctl_buf[7] = 2;
            rgb_5050_ctl_buf[8] = 2;
            rgb_5050_ctl_buf[9] = 2;
            break;
        case 5:
            rgb_5050_ctl_buf[0] = 2;
            rgb_5050_ctl_buf[1] = 2;
            rgb_5050_ctl_buf[2] = 2;
            rgb_5050_ctl_buf[3] = 1;
            rgb_5050_ctl_buf[4] = 0;
            rgb_5050_ctl_buf[5] = 1;
            rgb_5050_ctl_buf[6] = 2;
            rgb_5050_ctl_buf[7] = 2;
            rgb_5050_ctl_buf[8] = 2;
            rgb_5050_ctl_buf[9] = 2;
            break;
        case 6:
            rgb_5050_ctl_buf[0] = 2;
            rgb_5050_ctl_buf[1] = 2;
            rgb_5050_ctl_buf[2] = 2;
            rgb_5050_ctl_buf[3] = 2;
            rgb_5050_ctl_buf[4] = 2;
            rgb_5050_ctl_buf[5] = 2;
            rgb_5050_ctl_buf[6] = 2;
            rgb_5050_ctl_buf[7] = 2;
            rgb_5050_ctl_buf[8] = 2;
            rgb_5050_ctl_buf[9] = 2;
            break;
        }

        //������˸
        rgbw_on_off_status = rgbw_on_off_status1;
        rgb_time_cnt++;
        if (rgb_time_cnt > 600)
        {
            rgb_time_cnt = 2;
            if (1 == rgbw_on_off_status1)
                rgbw_on_off_status1 = LED_G_INDEX;
            else if (2 == rgbw_on_off_status1)
                rgbw_on_off_status1 = LED_B_INDEX;
            else if (4 == rgbw_on_off_status1)
                rgbw_on_off_status1 = LED_R_INDEX | LED_G_INDEX;
            else if (3 == rgbw_on_off_status1)
                rgbw_on_off_status1 = LED_G_INDEX | LED_B_INDEX;
            else if (5 == rgbw_on_off_status1)
                rgbw_on_off_status1 = LED_R_INDEX | LED_B_INDEX;
            else if (6 == rgbw_on_off_status1)
                rgbw_on_off_status1 = LED_R_INDEX | LED_G_INDEX | LED_B_INDEX;
            else
                rgbw_on_off_status1 = 1;
        }
        break;
    }

    led_rgb_5050_buff_update();
}

void rgb_5050_init_and_start(void)
{
    rgb_oneline_data_out();
    rgb_oneline_data_l();
    memset(rgb_5050_display_buf, 0x00, sizeof(rgb_5050_display_buf));
    sys_hi_timer_add(NULL, led_rgb_5050_scan, 10);

    led_rgb_5050_mode_set(POWERON_RGB_MODE);
    mode_cnt_refresh(2);
}

#endif
