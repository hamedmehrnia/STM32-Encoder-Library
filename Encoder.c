#include "Encoder.h"

void Encoder_Init(Encoder_t *encoder, uint8_t encoderMultiplier, TIM_HandleTypeDef *encoderTIMChannel){ // Initialize Encoder

	if (encoder == NULL || encoderTIMChannel == NULL) // filtering invalid inputs
	    return;

	if (encoderMultiplier == 0)
	    encoderMultiplier = 1;


	encoder->encoderMultiplier = encoderMultiplier;
	encoder->encoderTIM = encoderTIMChannel;
	encoder->position = 0;
	encoder->direction = ENCODER_DIR_NONE;
	encoder->lastCounter = (int16_t)__HAL_TIM_GET_COUNTER(encoder->encoderTIM);
}


void Encoder_Update(Encoder_t *encoder){
	if (encoder == NULL)
	    return;

    int16_t currentCounter = (int16_t)__HAL_TIM_GET_COUNTER(encoder->encoderTIM);
    int16_t diff = (int16_t)(currentCounter - encoder->lastCounter);

    while (diff >= encoder->encoderMultiplier)
        {
            encoder->direction = ENCODER_DIR_CW;
            encoder->position++;

            encoder->lastCounter += encoder->encoderMultiplier;
            diff -= encoder->encoderMultiplier;
        }

    while (diff <= -encoder->encoderMultiplier)
        {
            encoder->direction = ENCODER_DIR_CCW;
            encoder->position--;

            encoder->lastCounter -= encoder->encoderMultiplier;
            diff += encoder->encoderMultiplier;
        }
}



/**
 * Returns last rotation event.
 * Event is cleared after reading.
 */
EncoderDirection_t Encoder_GetEvent(Encoder_t *encoder)
{
	if (encoder == NULL)
	    return 0;

    EncoderDirection_t dir = encoder->direction;
    encoder->direction = ENCODER_DIR_NONE;
    return dir;
}


int32_t Encoder_GetPosition(Encoder_t *encoder) // returns Encoder's position
{
	if (encoder == NULL)
	    return 0;

    return encoder->position;
}

void Encoder_ResetPosition(Encoder_t *encoder) // resets Encoder's position
{
	if (encoder == NULL)
	    return;

    encoder->position = 0;
    encoder->lastCounter = (int16_t)__HAL_TIM_GET_COUNTER(encoder->encoderTIM);
}


