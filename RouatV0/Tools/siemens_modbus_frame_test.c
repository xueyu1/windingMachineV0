#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define VFD_ADDR                    ((uint8_t)0x40)
#define MODBUS_HOLDING_REG_ADDR(reg) ((uint16_t)((reg) - 40000U))
#define REG_CONTROL_WORD            MODBUS_HOLDING_REG_ADDR(40099U)
#define REG_SPEED_SETPOINT          MODBUS_HOLDING_REG_ADDR(40100U)

#define STW1_FAULT_ACK              ((uint16_t)0x04FF)
#define STW1_STOP                   ((uint16_t)0x047E)
#define STW1_FORWARD                ((uint16_t)0x047F)
#define STW1_REVERSE                ((uint16_t)0x0C7F)

#define SPEED_25_PERCENT            ((uint16_t)0x1000)

static uint16_t modbus_crc16_swapped(const uint8_t *buf, uint16_t count)
{
    uint16_t reg_crc = 0xffff;
    uint16_t i;

    while (count--) {
        reg_crc ^= *buf++;
        for (i = 0; i < 8; i++) {
            if (reg_crc & 0x0001) {
                reg_crc = (reg_crc >> 1) ^ 0xa001;
            } else {
                reg_crc = reg_crc >> 1;
            }
        }
    }

    return (uint16_t)((reg_crc << 8) | (reg_crc >> 8));
}

static uint16_t knob_to_speed(uint16_t knob)
{
    if (knob > 100U) {
        knob = 100U;
    }

    return (uint16_t)(((uint32_t)knob * SPEED_25_PERCENT) / 100U);
}

static uint16_t build_06(uint8_t *out, uint16_t reg, uint16_t value)
{
    uint16_t crc;
    uint16_t count = 0;

    out[count++] = VFD_ADDR;
    out[count++] = 0x06;
    out[count++] = (uint8_t)(reg >> 8);
    out[count++] = (uint8_t)(reg & 0x00ff);
    out[count++] = (uint8_t)(value >> 8);
    out[count++] = (uint8_t)(value & 0x00ff);

    crc = modbus_crc16_swapped(out, count);
    out[count++] = (uint8_t)(crc >> 8);
    out[count++] = (uint8_t)(crc & 0x00ff);

    return count;
}

static uint16_t build_10_two_regs(uint8_t *out, uint16_t start_reg, uint16_t value1, uint16_t value2)
{
    uint16_t crc;
    uint16_t count = 0;

    out[count++] = VFD_ADDR;
    out[count++] = 0x10;
    out[count++] = (uint8_t)(start_reg >> 8);
    out[count++] = (uint8_t)(start_reg & 0x00ff);
    out[count++] = 0x00;
    out[count++] = 0x02;
    out[count++] = 0x04;
    out[count++] = (uint8_t)(value1 >> 8);
    out[count++] = (uint8_t)(value1 & 0x00ff);
    out[count++] = (uint8_t)(value2 >> 8);
    out[count++] = (uint8_t)(value2 & 0x00ff);

    crc = modbus_crc16_swapped(out, count);
    out[count++] = (uint8_t)(crc >> 8);
    out[count++] = (uint8_t)(crc & 0x00ff);

    return count;
}

static void print_frame(const char *name, const uint8_t *frame, uint16_t len)
{
    uint16_t i;

    printf("%-34s", name);
    for (i = 0; i < len; i++) {
        printf("%02X", frame[i]);
        if (i + 1U < len) {
            printf(" ");
        }
    }
    printf("\n");
}

int main(int argc, char *argv[])
{
    uint8_t frame[32];
    uint16_t len;
    uint16_t knob = 100U;
    uint16_t speed;

    if (argc >= 2) {
        knob = (uint16_t)atoi(argv[1]);
    }
    speed = knob_to_speed(knob);

    printf("Siemens VFD Modbus RTU frame test\n");
    printf("slave address : %u (0x%02X)\n", VFD_ADDR, VFD_ADDR);
    printf("knob          : %u / 100\n", knob);
    printf("speed setpoint: %u (0x%04X), max 25%% = 4096 (0x1000)\n\n", speed, speed);

    len = build_06(frame, REG_CONTROL_WORD, STW1_FAULT_ACK);
    print_frame("06 clear fault addr40099=0x04FF", frame, len);

    len = build_06(frame, REG_CONTROL_WORD, STW1_STOP);
    print_frame("06 stop addr40099=0x047E", frame, len);

    len = build_06(frame, REG_SPEED_SETPOINT, speed);
    print_frame("06 speed addr40100=knob", frame, len);

    len = build_06(frame, REG_CONTROL_WORD, STW1_FORWARD);
    print_frame("06 forward addr40099=0x047F", frame, len);

    len = build_06(frame, REG_CONTROL_WORD, STW1_REVERSE);
    print_frame("06 reverse addr40099=0x0C7F", frame, len);

    printf("\n");

    len = build_10_two_regs(frame, REG_CONTROL_WORD, STW1_STOP, speed);
    print_frame("10 stop+speed addr40099/40100", frame, len);

    len = build_10_two_regs(frame, REG_CONTROL_WORD, STW1_FORWARD, speed);
    print_frame("10 forward+speed addr40099/40100", frame, len);

    len = build_10_two_regs(frame, REG_CONTROL_WORD, STW1_REVERSE, speed);
    print_frame("10 reverse+speed addr40099/40100", frame, len);

    return 0;
}
