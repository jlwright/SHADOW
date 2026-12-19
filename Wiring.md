# Body
### Arduino Mega ADK
| Mega ADK | Module | Pin |
| --- | --- | --- |
| D6 | Cytron | IN1 (PWM, left) |
| D3 | Cytron | AN1 (direction, left) |
| D5 | Cytron | IN2 (PWM, right) |
| D2 | Cytron | AN2 (direction, right) |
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

<br>
<br>

## Power Connection Diagram

```mermaid
flowchart LR
  BAT["Two 24 V batteries<br/>in parallel"]

  subgraph BODY_POWER["Body"]
    CYTRON_FUSE["30 A fuse"]
    CYTRON["Cytron<br/>24 V"]
    D24T12["24 V to 12 V converter"]
    FUSE12["12 V fuse block"]
    MEGA12["Mega ADK"]
    SYREN12["SyRen 10A"]
    AMP12["Amplifier"]
    D12T5["12 V to 5 V converter"]
    PCA_BODY["Body PCA9685"]
    MP3["MP3 board<br/>5 V from Mega"]
  end

  subgraph DOME_POWER["Dome"]
    SLIP["Slip ring<br/>30 A fuse"]
    D24T5["24 V to 5 V converter"]
    BUS_A["5 V Bus A<br/>~10 A"]
    POGO["Pogo connector<br/>2 A per pin"]
    BUS_B["5 V Bus B<br/>~12 A"]
    DOME_MEGA["Mega 2560"]
    PCA1["PCA9685 0x40"]
    MOTORS["Motor drivers 1A, 1B, 2A, 2B, 3A"]
    PCA2["PCA9685 0x41"]
    PCA3["PCA9685 0x42"]
    KEYESTUDIO["Keyestudio"]
    HP3["Teeces HP3"]
  end

  BAT -->|"24 V +"| CYTRON_FUSE --> CYTRON
  BAT -->|"24 V +"| D24T12
  BAT -->|"24 V +"| SLIP
  BAT ---|"Ground"| CYTRON
  BAT ---|"Ground"| D24T12
  BAT ---|"Ground"| SLIP

  D24T12 -->|"12 V +"| FUSE12
  FUSE12 -->|"Fused 12 V"| MEGA12
  FUSE12 -->|"Fused 12 V"| SYREN12
  FUSE12 -->|"Fused 12 V"| AMP12
  FUSE12 -->|"12 V +"| D12T5
  D12T5 -->|"5 V +"| PCA_BODY

  MEGA12 -->|"5 V"| MP3

  SLIP -->|"24 V +"| D24T5
  D24T5 -->|"5 V +"| BUS_A
  BUS_A --> DOME_MEGA
  BUS_A --> PCA1
  BUS_A --> MOTORS
  BUS_A -->|"5 V / ground"| POGO
  POGO -->|"5 V +"| BUS_B
  BUS_B --> PCA2
  BUS_B --> PCA3
  BUS_B --> KEYESTUDIO
  BUS_B --> HP3
```

## Pin Wiring Connection Diagram

```mermaid
flowchart LR
  subgraph CONTROLLER["Controllers"]
    LEFT["PS3 Move Navigation<br/>primary"]
    RIGHT["PS3 Move Navigation<br/>secondary"]
  end

  subgraph BODY["Body - Mega ADK"]
    MEGA["Arduino Mega ADK"]
    USBH["USB Host Shield"]
    MP3["DIYables MP3"]
    SYREN["SyRen 10A"]
    CYTRON["Cytron SmartDriveDuo-30"]
    PCA_BODY["PCA9685 0x40"]
  end

  subgraph DOME["Dome - Mega 2560"]
    DOME_MEGA["Arduino Mega 2560"]
    MOT1["Drivers 1A and 1B"]
    MOT2["Drivers 2A and 2B"]
    MOT3["Driver 3A"]
    LIMITS["Limit switches"]
    PCA1["PCA9685 0x40"]
    PCA2["PCA9685 0x41"]
    PCA3["PCA9685 0x42"]
    POGO["Pogo connector"]
  end

  LEFT <-->|"Bluetooth"| USBH
  RIGHT <-->|"Bluetooth"| USBH
  USBH <-->|"USB"| MEGA

  MEGA -->|"D6 PWM/IN1"| CYTRON
  MEGA -->|"D3 DIR/AN1"| CYTRON
  MEGA -->|"D5 PWM/IN2"| CYTRON
  MEGA -->|"D2 DIR/AN2"| CYTRON

  MEGA -->|"D16 TX2 -> S1<br/>9600 baud"| SYREN
  MEGA -->|"D18 TX1 -> MP3 RX"| MP3
  MEGA -->|"D19 RX1 <- MP3 TX"| MP3
  MP3 -->|"Audio"| AMP["Amplifier"]
  AMP --> SPEAKER["Speakers"]
  MEGA -->|"D49"| TOP_ARM["Utility arm - top"]
  MEGA -->|"D50"| BOTTOM_ARM["Utility arm - bottom"]
  MEGA <-->|"D20 SDA / D21 SCL"| PCA_BODY

  MEGA <-->|"D14/TX3 -> D15/RX3<br/>115200 baud"| DOME_MEGA
  MEGA <-->|"D15/RX3 <- D14/TX3"| DOME_MEGA

  DOME_MEGA -->|"D2/D3"| MOT1
  DOME_MEGA -->|"D4/D5"| MOT1
  DOME_MEGA -->|"D6/D7"| MOT2
  DOME_MEGA -->|"D8/D9"| MOT2
  DOME_MEGA -->|"D10/D11"| MOT3
  DOME_MEGA -->|"D12"| TEECES["Teeces HP3"]
  DOME_MEGA -->|"D13"| MAGIC["Magic Panel"]
  DOME_MEGA -->|"D22-D31"| LIMITS
  DOME_MEGA <-->|"D20 SDA / D21 SCL"| PCA1
  DOME_MEGA <-->|"Pogo I2C"| POGO
  POGO -->|"Pogo SDA/SCL"| PCA2
  PCA2 <-->|"I2C daisy chain"| PCA3
  POGO -->|"MP / HP signal"| KEYESTUDIO["Keyestudio"]
  POGO -->|"HP3 signal"| HP3["Teeces HP3"]
```

### Detailed Pin Connections

| Source | Destination | Pin or bus |
| --- | --- | --- |
| Mega ADK | Cytron left motor | D6 PWM/IN1, D3 direction/AN1 |
| Mega ADK | Cytron right motor | D5 PWM/IN2, D2 direction/AN2 |
| Mega ADK | SyRen 10A | D16/TX2 to S1 |
| Mega ADK | DIYables MP3 | D18/TX1 to RX; D19/RX1 to TX |
| Mega ADK | Dome Mega 2560 | D14/TX3 to D15/RX3 |
| Dome Mega 2560 | Mega ADK | D15/RX3 to D14/TX3 |
| Mega ADK | Body PCA9685 | D20/SDA, D21/SCL |
| Dome Mega 2560 | PCA9685 0x40 | D20/SDA, D21/SCL |
| Mega ADK | Top utility arm | D49 |
| Mega ADK | Bottom utility arm | D50 |
| Dome Mega 2560 | Motor driver 1A | D2 IN1, D3 IN2 |
| Dome Mega 2560 | Motor driver 1B | D4 IN3, D5 IN4 |
| Dome Mega 2560 | Motor driver 2A | D6 IN1, D7 IN2 |
| Dome Mega 2560 | Motor driver 2B | D8 IN3, D9 IN4 |
| Dome Mega 2560 | Motor driver 3A | D10 IN1, D11 IN2 |
| Dome Mega 2560 | Teeces HP3 | D12 |
| Dome Mega 2560 | Magic Panel | D13 |
| Dome Mega 2560 | Periscope limit switches | D22 top NO, D23 bottom NO |
| Dome Mega 2560 | Bad motivator limit switches | D24 top NO, D25 bottom NO |
| Dome Mega 2560 | Zapper limit switches | D26 top NO, D27 bottom NO |
| Dome Mega 2560 | Life-form scanner limit switches | D28 top NO, D29 bottom NO |
| Dome Mega 2560 | LF limit switches | D30 top NO, D31 bottom NO |

### PCA9685 Channel Map

| Channel | PCA1 - 0x40 | PCA2 - 0x41 | PCA3 - 0x42 |
| ---: | --- | --- | --- |
| 0 | -- | PP1 | PP2 |
| 1 | -- | PP5 | P1 |
| 2 | -- | PP6 | P2 |
| 3 | -- | P10 | P3 |
| 4 | Z Arm | P11 | P4 |
| 5 | Z Turn | P13 | P7 |
| 6 | P Turn | HP1 X | HP2 X |
| 7 | LF Turn | HP1 Y | HP2 Y |
| 8 | Z LED | -- | HP3 X |
| 9 | BM LED | -- | HP3 Y |
| 10 | LF LED | -- | -- |
| 11 | P LED | -- | -- |
| 12-15 | -- | -- | -- |

> Servo names and channel assignments in this map are taken from `Wiring.md`.

## Power and Ground Notes

- Two 24 V batteries in parallel feed the Cytron and the body 24 V distribution.
- The 24 V-to-12 V converter feeds a fuse block, then the Arduino Mega ADK,
  SyRen 10A, and amplifier. The MP3 board is powered from the Mega ADK 5 V
  rail rather than directly from the fuse block.
- The 12 V-to-5 V converter powers the body PCA9685.
- A 30 A fuse protects the 24 V slip-ring conductor inside the body. The dome
  24 V-to-5 V converter supplies dome 5 V bus A and 5 V bus B through the pogo
  connector.
- Bus A supplies the dome Mega 2560, PCA9685 0x40, and motor drivers 1A, 1B,
  2A, 2B, and 3A. Ground bus A returns through the converter and slip ring.
- Bus B supplies PCA9685 0x41, the Keyestudio module, and Teeces HP3.
  PCA9685 0x42 is daisy chained from 0x41. Bus B uses the pogo connector's
  common ground return.
- Limit switches are normally open (`NO`) contacts in the documented dome
  configuration.

### Suggested Fuse Ratings

The values below are starting recommendations, not a substitute for checking
each component's measured load and the converters' continuous/current ratings.
The current project preference is standard fast-blow fuses.

| Circuit | Suggested fuse | Rationale |
| --- | ---: | --- |
| Cytron SmartDriveDuo-30 24 V input | 30 A | Matches the supplied slip-ring protection and the Cytron's 30 A continuous class. |
| Cytron left and right motor outputs | 30 A module input protection | The motors have a 17 A continuous and 120 A stall rating; motor leads and Cytron current limits must also be individually evaluated. |
| Battery/main 24 V distribution | 30 A | Protect the common feed; verify against battery leads, connectors, and the converter ratings. |
| Mega ADK 12 V branch | 2 A | Mega logic and USB-host load; no 12 V motor loads should share this branch. |
| SyRen 10A 12 V branch | 10 A | Near the controller's 10 A continuous rating; verify motor stall current and separate motor supply rules. |
| Amplifier 12 V branch | 15 A | Starting value until the amplifier's actual maximum 12 V current is measured. |
| Body 12 V-to-5 V/PCA9685 converter input | 3 A | Starting value; include the total body PCA9685 and servo current when sizing. |
| Slip ring 24 V conductor | 30 A | Supplied 30 A in-body fuse. Confirm both slip-ring contacts and ring wiring are rated for this fuse and fault current. |
| Dome 24 V-to-5 V converter input | 10-15 A | Depends on 5 V bus A/B total load and converter efficiency. |
| 5 V bus A | 10 A branch fuse | Estimated maximum load of approximately 10 A. |
| Pogo connector 5 V supply | At least six 5 V pins | Each pogo contact is rated 2 A. The stated Bus B load of 12 A and Bus A load of 10 A must use several parallel positive pins, plus several parallel ground pins. |
| 5 V bus B | 12 A branch fuse | Estimated maximum load of approximately 12 A. Add individual protection for the connected modules if practical. |

The 24 V batteries should not be fused only at the individual 24 V branches:
place an appropriate battery-side disconnect/protection upstream as well.
The exact fuse types and holders must be rated for the battery short-circuit
current and enclosure environment.

### Loads Still Requiring Verification

The following values still require confirmation before final fuse selection:

1. The measured or nameplate continuous and stall current of each dome motor
   and foot motor.
2. The amplifier's maximum 12 V supply current at normal and clipping volume.
   A measured value is required because the 15 A starting recommendation is
   not yet supported by a nameplate or measurement.
3. The continuous and surge current rating of each 24 V-to-12 V, 12 V-to-5 V,
   and 24 V-to-5 V converter.
4. The maximum 5 V load for bus A and bus B, including all servos and LED
   loads at full output.
5. The continuous current rating of each pogo/pin contact and slip-ring ring.
6. Whether the dome motor drivers are independently fused or share a common
   dome bus.

### Pogo and Bus Capacity

The 12-pin pogo is rated for 2 A per pin. Pin 1 is 5 V positive and pin 2 is
5 V ground. Bus B is estimated at 12 A and bus A at 10 A. Because each bus
exceeds the rating of a single pogo contact, both 5 V and ground must be
distributed across multiple pogo pins, not just pins 1 and 2/10. The exact
mapping must also be checked against the dome and body connector pinouts.

The left/right motors are rated for 17 A continuous and 120 A stall each.
A 30 A fast-blow Cytron input fuse may operate on stall or startup without
separate motor current limiting. Verify the Cytron's configured current limit,
motor lead gauge, and controller behavior before energizing. A battery-side
disconnect and a short-circuit-rated fuse remain mandatory.