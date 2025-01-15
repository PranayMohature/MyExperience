#include <stdio.h>

void displayInfo(unsigned int period, unsigned int frequency, unsigned char duty_cycle);
unsigned int calculatePeriod(unsigned int duty_cycle, unsigned int freq_num);
unsigned int calculateFrequency(unsigned int period);

#define PWM_Freq_Num   1      // Highest possible PWM Frequency


int main(void)
{
    unsigned char duty_cycle;
    unsigned int period, frequency;

    while(1)
    {
        printf("Enter duty cycle (0-100, or -1 to exit): ");
        scanf("%hhu", &duty_cycle);

        // Exit if user inputs -1
        if (duty_cycle == (unsigned char)-1)
            break;

        period = calculatePeriod(duty_cycle, PWM_Freq_Num);   
        frequency = calculateFrequency(period); 

        displayInfo(period, frequency, duty_cycle);
    }

    return 0;
}

void displayInfo(unsigned int period, unsigned int frequency, unsigned char duty_cycle)
{
    printf("Duty Cycle: %u%%\n", duty_cycle);
    printf("Frequency: %u Hz\n", frequency);
    printf("Time Period: %u microseconds\n", period);
}

unsigned int calculatePeriod(unsigned int duty_cycle, unsigned int freq_num)
{
    return (1000000UL * duty_cycle) / (freq_num * 255); // Assuming clock frequency of 1 MHz
}
unsigned int calculateFrequency(unsigned int period)
{
    return 1000000UL / period;
}
     