# Body
### Arduino Mega ADK
| Mega ADK | Module | Pin |
| --- | --- | --- |
| D4 | Cytron | IN1 (PWM, left) |
| D5 | Cytron | AN1 (direction, left) |
| D7 | Cytron | IN2 (PWM, right) |
| D6 | Cytron | AN2 (direction, right) |
| D14 / TX3 | Dome Arduino | D15 / RX3 |
| D15 / RX3 | Dome Arduino | D14 / TX3 |
| D16 / TX2 | SyRen 10A | S1 (serial input) |
| D18 / TX1 | MP3 Board | RX |
| D19 / RX1 | MP3 Board | TX |
| D20 / SDA | PCA9685 | SDA |
| D21 / SCL | PCA9685 | SCL |

<br>
<br>

# Dome
### Arduino Mega 2560
| Mega 2560 | Module | Pin |
| --- | --- | --- |
| D2 | Motor Driver 1A | IN1 |
| D3 | Motor Driver 1A | IN2 |
| D4 | Motor Driver 1B | IN3 |
| D5 | Motor Driver 1B | IN4 |
| D6 | Motor Driver 2A | IN1 |
| D7 | Motor Driver 2A | IN2 |
| D8 | Motor Driver 2B | IN3 |
| D9 | Motor Driver 2B | IN4 |
| D10 | Motor Driver 3A | IN1 |
| D11 | Motor Driver 3A | IN2 |
| D12 | Teeces | HP3 |
| D13 | Magic Panel | D0 |
| D14 | Body Arduino | D15 |
| D15 | Body Arduino | D14 |
| D20 / SDA | PCA9685 | SDA |
| D21 / SCL | PCA9685 | SCL |
| D22 | Limit P_Top | NO |
| D23 | Limit P_Bot | NO |
| D24 | Limit BM_Top | NO |
| D25 | Limit BM_Bot | NO |
| D26 | Limit Z_Top | NO |
| D27 | Limit Z_Bot | NO |
| D28 | Limit LS_Top | NO |
| D29 | Limit LS_Bot | NO |
| D30 | Limit LF_Top | NO |
| D31 | Limit LF_Bot | NO |


### PCA9685 Servo Drivers
| Channel | PCA1 (0x40) | PCA2 (0x41) | PCA3 (0x42) |
| --- | --- | --- | --- |
| 0 | -- | PP1 | PP2 |
| 1 | -- | PP5 | P1 |
| 2 | -- | PP6 | P2 |
| 3 | -- | P10 | P3 |
| 4 | Z Arm | P11 | P4 |
| 5 | Z Turn | P13 | P7 |
| 6 | P Turn | HP1_X | HP2_X |
| 7 | LF Turn | HP1_Y | HP2_Y |
| 8 | Z LED | -- | HP3_X |
| 9 | BM LED | -- | HP3_Y |
| 10 | LF LED | -- |  -- | 
| 11 | P LED | -- |  -- | 
| 12 | -- | -- |  -- | 
| 13 | -- | -- |  -- | 
| 14 | -- | -- |  -- | 
| 15 | -- | -- |  -- | 