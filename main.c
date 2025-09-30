#include <stdint.h>
#include "tm4c123gh6pm.h"

#define NVIC_IPR7_R            (*((volatile uint32_t *)0xE000E41C))
#define NVIC_ISER0_R           (*((volatile uint32_t *)0xE000E100))
#define SYST_CVR               (*((volatile uint32_t *)0xE000E018))
#define SYST_RVR               (*((volatile uint32_t *)0xE000E014))
#define SYST_CSR               (*((volatile uint32_t *)0xE000E010))

#define LED_RED     0x02
#define LED_BLUE    0x04
#define LED_GREEN   0x08
#define LED_MASK    (LED_RED | LED_BLUE | LED_GREEN)

#define SW2_MASK    0x01

void portf_init(void);
void GPIOPortF_Handler(void);
void SysTick_Handler(void);

void portf_init(void) {
    volatile unsigned long delay;
    SYSCTL_RCGC2_R |= 0x20;
    delay = SYSCTL_RCGC2_R;
    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R   |= SW2_MASK;
    GPIO_PORTF_LOCK_R = 0;
    GPIO_PORTF_DIR_R   |= LED_MASK;
    GPIO_PORTF_DEN_R   |= LED_MASK;
    GPIO_PORTF_DIR_R   &= ~SW2_MASK;
    GPIO_PORTF_DEN_R   |= SW2_MASK;
    GPIO_PORTF_PUR_R   |= SW2_MASK;
    GPIO_PORTF_IM_R  &= ~SW2_MASK;
    GPIO_PORTF_IS_R  &= ~SW2_MASK;
    GPIO_PORTF_IBE_R &= ~SW2_MASK;
    GPIO_PORTF_IEV_R &= ~SW2_MASK;
    GPIO_PORTF_ICR_R  = SW2_MASK;
    GPIO_PORTF_IM_R  |= SW2_MASK;
    NVIC_IPR7_R = (NVIC_IPR7_R & 0xF0FFFFFF) | (3 << 21);
    NVIC_ISER0_R |= (1 << 30);
}

void GPIOPortF_Handler(void) {
    if (GPIO_PORTF_MIS_R & SW2_MASK) {
        GPIO_PORTF_DATA_R ^= LED_BLUE;
        GPIO_PORTF_ICR_R = SW2_MASK;
    }
}

void SysTick_Handler(void) {
    GPIO_PORTF_DATA_R ^= LED_RED;
}

int main(void) {
    portf_init();
    SYST_CVR = 0;
    SYST_RVR = 16000000 - 1;
    SYST_CSR = 7;
    __asm("    CPSIE   I");
    while (1) {}
}
