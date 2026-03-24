/*
 * bai2.c
 *
 *  Created on: Mar 24, 2026
 *      Author: acr
 */

#include <stdint.h>

#define RCC_BASE_ADDR           0x40023800UL
#define RCC_CFGR_REG_OFFSET     0x08UL
#define RCC_CR_REG_OFFSET       0x00UL
#define RCC_CFGR_REG_ADDR       (RCC_BASE_ADDR + RCC_CFGR_REG_OFFSET)
#define RCC_CR_REG_ADDR         (RCC_BASE_ADDR + RCC_CR_REG_OFFSET)
#define GPIOA_BASE_ADDR         0x40020000UL

int main(void)
{
    /* Bước 3: Khai báo con trỏ tới thanh ghi CR và CFGR */

	uint32_t *pRccCrReg   = (uint32_t*) RCC_CR_REG_ADDR;
    uint32_t *pRccCfgrReg = (uint32_t*) RCC_CFGR_REG_ADDR;

    /* Bước 4: Cho phép HSE hoạt động */
    *pRccCrReg |= (1UL << 16);

    /* Bước 5: Đợi HSE ổn định */
    while( !(*pRccCrReg & (1UL << 17)) );

    /* Bước 6: Chuyển System Clock sang HSE
       SW[1:0] = 01 */
    *pRccCfgrReg &= ~(0x3UL << 0);
    *pRccCfgrReg |=  (1UL << 0);

    /* Bước 7: Chọn HSE làm nguồn cho MCO1
       MCO1[1:0] = 10  -> bit 22 = 1, bit 21 = 0 */
    *pRccCfgrReg &= ~(0x3UL << 21);
    *pRccCfgrReg |=  (1UL << 22);

    /* Bước 8: Prescaler MCO1 = 4
       MCO1PRE[2:0] = 110 -> bit 26 = 1, bit 25 = 1, bit 24 = 0 */
    *pRccCfgrReg &= ~(0x7UL << 24);
    *pRccCfgrReg |=  (1UL << 25);
    *pRccCfgrReg |=  (1UL << 26);

    /* Bước 9.1: Bật clock cho GPIOA
       RCC_AHB1ENR offset = 0x30, GPIOAEN bit 0 */
    uint32_t *pRCCAhb1Enr = (uint32_t*)(RCC_BASE_ADDR + 0x30UL);
    *pRCCAhb1Enr |= (1UL << 0);

    /* Bước 9.2: Cấu hình PA8 là alternate function
       MODER8[1:0] = 10 -> bit 17:16 */
    uint32_t *pGPIOAModeReg = (uint32_t*)(GPIOA_BASE_ADDR + 0x00UL);
    *pGPIOAModeReg &= ~(0x3UL << 16);
    *pGPIOAModeReg |=  (0x2UL << 16);

    /* Bước 9.3: Chọn AF0 cho PA8
       AFRH cho pin 8..15, PA8 dùng nibble đầu tiên */
    uint32_t *pGPIOAAltFunHighReg = (uint32_t*)(GPIOA_BASE_ADDR + 0x24UL);
    *pGPIOAAltFunHighReg &= ~(0xFUL << 0);

    while (1)
    {
        /* HSE đã được xuất ra chân PA8 qua MCO1 */
    }
}
