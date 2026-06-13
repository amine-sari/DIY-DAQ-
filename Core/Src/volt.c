

#include "volt.h"


float Get_voltage(ADC_HandleTypeDef *hadc){

    ADC_ChannelConfTypeDef sConfig = {0};

    // Configure ADC for MQ-8 (Channel 0)
    sConfig.Channel = ADC_CHANNEL_1;
    sConfig.Rank = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
    HAL_ADC_ConfigChannel(hadc, &sConfig);

    float vlotage = 0;

    // Take 300 samples for averaging
    for(int i = 0; i < 30; i++){
        HAL_ADC_Start(hadc);
        while(HAL_ADC_PollForConversion(hadc, 1000) != HAL_OK);
        vlotage += HAL_ADC_GetValue(hadc);
        HAL_ADC_Stop(hadc);
    }

    // Math conversions
    vlotage /= 30.0f;
    vlotage = (vlotage / 4096.0f) * 3.49f;
    vlotage *= 3.0f;

    return vlotage;

}
