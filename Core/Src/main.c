#include "../Inc/init.h"

//Глобальные переменные для графиков в STMViewer
uint8_t led_count = 0;        // Количество активных светодиодов (0..6)
uint8_t swap_buttons = 0;     // 0 - обычный режим, 1 - кнопки 1 и 2 поменяны местами
uint32_t blink_period = 500;  // Период мерцания в мс (меньше = выше частота)

uint8_t led1_state = 0;       // PB0 (встроенный зелёный)
uint8_t led2_state = 0;       // PB7 (встроенный синий)
uint8_t led3_state = 0;       // PB14 (встроенный красный)
uint8_t led4_state = 0;       // PD2 (внешний 4)
uint8_t led5_state = 0;       // PD3 (внешний 5)
uint8_t led6_state = 0;       // PD4 (внешний 6)

//Задержка на пустом цикле (~1 мс при частоте 16 МГц)
void delay_ms(uint32_t ms) {
    for (uint32_t i = 0; i < ms * 2000; i++) {
        __NOP();
    }
}

//Управление всеми 6 светодиодами
void Update_LEDs(uint8_t blink_on) {
    //Светодиод 1 (PB0) — прямое обращение к памяти
    if (blink_on && led_count >= 1) {
        *(uint32_t*)(0x40020400UL + 0x18UL) = 0x00000001UL;
        led1_state = 1;
    } else {
        *(uint32_t*)(0x40020400UL + 0x18UL) = 0x00010000UL;
        led1_state = 0;
    }

    //Светодиод 2 (PB7) — собственные макросы
    if (blink_on && led_count >= 2) {
        MY_SET_BIT(MY_GPIOB_BSRR, MY_PIN7_BSRR_SET);
        led2_state = 1;
    } else {
        MY_SET_BIT(MY_GPIOB_BSRR, MY_PIN7_BSRR_RESET);
        led2_state = 0;
    }

    //Светодиод 3 (PB14) — CMSIS
    if (blink_on && led_count >= 3) {
        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BS_14);
        led3_state = 1;
    } else {
        SET_BIT(GPIOB->BSRR, GPIO_BSRR_BR_14);
        led3_state = 0;
    }

    //Светодиод 4 (PD2) — CMSIS
    if (blink_on && led_count >= 4) {
        SET_BIT(GPIOD->BSRR, GPIO_BSRR_BS_2);
        led4_state = 1;
    } else {
        SET_BIT(GPIOD->BSRR, GPIO_BSRR_BR_2);
        led4_state = 0;
    }

    //Светодиод 5 (PD3) — CMSIS
    if (blink_on && led_count >= 5) {
        SET_BIT(GPIOD->BSRR, GPIO_BSRR_BS_3);
        led5_state = 1;
    } else {
        SET_BIT(GPIOD->BSRR, GPIO_BSRR_BR_3);
        led5_state = 0;
    }

    //Светодиод 6 (PD4) — CMSIS
    if (blink_on && led_count >= 6) {
        SET_BIT(GPIOD->BSRR, GPIO_BSRR_BS_4);
        led6_state = 1;
    } else {
        SET_BIT(GPIOD->BSRR, GPIO_BSRR_BR_4);
        led6_state = 0;
    }
}

int main(void) {
    GPIO_Ini();

    uint32_t btn1_hold = 0;
    uint32_t btn2_hold = 0;
    uint32_t btn3_hold = 0;
    uint8_t btn3_long_done = 0;

    uint32_t blink_timer = 0;
    uint8_t blink_phase = 1;

    while (1) {
        //Считывание состояния кнопок
        uint8_t b1 = (READ_BIT(GPIOC->IDR, GPIO_IDR_IDR_13) != 0) ? 1 : 0;
        uint8_t b2 = (READ_BIT(GPIOD->IDR, GPIO_IDR_IDR_0)  != 0) ? 1 : 0;
        uint8_t b3 = (READ_BIT(GPIOD->IDR, GPIO_IDR_IDR_1)  != 0) ? 1 : 0;

        //Обработка Кнопки 1 (PC13)
        if (b1) {
            btn1_hold += 10;
            if (btn1_hold >= 500) {
                if (blink_period > 60) {
                    blink_period -= 10; // Длинное нажатие: увеличиваем частоту
                }
            }
        } else {
            if (btn1_hold >= 30 && btn1_hold < 500) {
                if (swap_buttons == 0) {
                    if (led_count < 6) led_count++; // Включаем 1 -> 12 -> ... -> 123456
                } else {
                    if (led_count > 0) led_count--; // Если кнопки поменяны — выключаем
                }
            }
            btn1_hold = 0;
        }

        //Обработка Кнопки 2 (PD0)
        if (b2) {
            btn2_hold += 10;
            if (btn2_hold >= 500) {
                if (blink_period < 2000) {
                    blink_period += 10; // Длинное нажатие: уменьшаем частоту
                }
            }
        } else {
            if (btn2_hold >= 30 && btn2_hold < 500) {
                if (swap_buttons == 0) {
                    if (led_count > 0) led_count--; // Выключаем в обратном порядке
                } else {
                    if (led_count < 6) led_count++; // Если кнопки поменяны — включаем
                }
            }
            btn2_hold = 0;
        }

        //Обработка Кнопки 3 (PD1)
        if (b3) {
            btn3_hold += 10;
            if (btn3_hold >= 500 && !btn3_long_done) {
                led_count = 0;          // Длинное нажатие: выключаем всё
                blink_period = 500;
                btn3_long_done = 1;
            }
        } else {
            if (btn3_hold >= 30 && btn3_hold < 500) {
                swap_buttons = !swap_buttons; // Короткое нажатие: меняем кнопки 1 и 2
            }
            btn3_hold = 0;
            btn3_long_done = 0;
        }

        //Мерцание на циклах без таймеров
        blink_timer += 10;
        if (blink_timer >= (blink_period / 2)) {
            blink_timer = 0;
            blink_phase = !blink_phase;
        }

        Update_LEDs(blink_phase);
        delay_ms(10);
    }
}

