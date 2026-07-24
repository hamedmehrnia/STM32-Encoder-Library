# STM32-Encoder-Library

Encoder library for STM32, built on HAL and Timer Encoder Mode.

---

## Features

- Lightweight and easy to use
- Based on STM32 HAL
- Uses Timer Encoder Mode
- Position tracking
- Clockwise / Counter-clockwise event detection
- Configurable encoder multiplier
- Supports multiple encoder instances

---

## Requirements

- STM32 HAL Driver
- Timer configured in Encoder Mode
  
---

## Usage

### 1. Configure the timer

Configure a timer in **Encoder Mode** using STM32CubeMX.

### 2. Create an encoder instance

```c
Encoder_t encoder;
```

### 3. Initialize the encoder

```c
Encoder_Init(&encoder, 4, &htim2);
```

| Parameter | Description |
|-----------|-------------|
| `&encoder` | Encoder object |
| `4` | Encoder multiplier (counts per step) |
| `&htim2` | Timer configured in Encoder Mode |

### 4. Update the encoder

Call `Encoder_Update()` periodically inside the main loop.

```c
while (1)
{
    Encoder_Update(&encoder);

    switch (Encoder_GetEvent(&encoder))
    {
        case ENCODER_DIR_CW:
            // Clockwise
            break;

        case ENCODER_DIR_CCW:
            // Counter-clockwise
            break;

        default:
            break;
    }
}
```

---

## API

### `Encoder_Init()`

Initializes an encoder instance.

```c
void Encoder_Init(
    Encoder_t *encoder,
    uint8_t encoderMultiplier,
    TIM_HandleTypeDef *encoderTIM);
```

---

### `Encoder_Update()`

Updates the encoder state.

```c
void Encoder_Update(Encoder_t *encoder);
```

Call this function periodically.

---

### `Encoder_GetEvent()`

Returns the latest rotation event.

```c
EncoderDirection_t Encoder_GetEvent(
    Encoder_t *encoder);
```

Returns:

- `ENCODER_DIR_NONE`
- `ENCODER_DIR_CW`
- `ENCODER_DIR_CCW`

> **Note:** The event is cleared after reading.

---

### `Encoder_GetPosition()`

Returns the current encoder position.

```c
int32_t Encoder_GetPosition(
    Encoder_t *encoder);
```

---

### `Encoder_ResetPosition()`

Resets the encoder position to zero.

```c


void Encoder_ResetPosition(
    Encoder_t *encoder);
```

---

## License

This project is licensed under the MIT License.
