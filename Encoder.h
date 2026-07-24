#ifndef INC_ENCODER_H_
#define INC_ENCODER_H_

#include <stdint.h>
#include <stdbool.h>
#include "stm32f1xx_hal.h"

typedef enum
{
    ENCODER_DIR_NONE = 0, // base
    ENCODER_DIR_CW = 1, // clockwise
    ENCODER_DIR_CCW = -1 // anticlockwise

} EncoderDirection_t;

typedef struct {
	int32_t position; // // Current encoder position
	EncoderDirection_t direction; // // Timer counter value from previous update
	int16_t lastCounter ;
	uint8_t encoderMultiplier ;
	TIM_HandleTypeDef *encoderTIM; // TIM channel of Encoder

} Encoder_t;



void Encoder_Init(Encoder_t *encoder, uint8_t encoderMultiplier, TIM_HandleTypeDef *encoderTIMChannel);
void Encoder_Update(Encoder_t *encoder);
EncoderDirection_t Encoder_GetEvent(Encoder_t *encoder);
int32_t Encoder_GetPosition(Encoder_t *encoder);
void Encoder_ResetPosition(Encoder_t *encoder);

#endif /* INC_ENCODER_H_ */
