#include "pico/stdlib.h"
#include <i2c_fifo.h>
#include <i2c_slave.h>

static const uint I2C_SLAVE_ADDRESS = 0x17;
static const uint I2C_BAUDRATE = 100000; // 100 kHz

// ピン設定.
static const uint I2C_SLAVE_SDA_PIN = 2; // 2
static const uint I2C_SLAVE_SCL_PIN = 3; // 3

static struct
{
	uint8_t result = 1;
	uint8_t address;
} context;

const uint LED_PIN = 25;
static unsigned char blink_state = 1;

static void setup_blink()
{
	gpio_init(LED_PIN);
	gpio_set_dir(LED_PIN, GPIO_OUT);	
}

static void blink()
{
	gpio_put(LED_PIN, blink_state);
	blink_state ^= 1;
}

static void i2c_slave_handler(i2c_inst_t *i2c, i2c_slave_event_t event)
{
    switch (event) {
    case I2C_SLAVE_RECEIVE: // master has written some data
        // nothing to do.
        break;
    case I2C_SLAVE_REQUEST: // master is requesting data
        i2c_write_byte(i2c, context.result);
        context.result += 1;
        i2c_write_byte(i2c, context.result);
        context.result += 1;
        context.result %= 8;
        blink();
        break;
    case I2C_SLAVE_FINISH: // master has signalled Stop / Restart
        // nothing to do.
        break;
    default:
        break;
    }
}

static void setup_slave()
{
    gpio_init(I2C_SLAVE_SDA_PIN);
    gpio_set_function(I2C_SLAVE_SDA_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SLAVE_SDA_PIN);

    gpio_init(I2C_SLAVE_SCL_PIN);
    gpio_set_function(I2C_SLAVE_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SLAVE_SCL_PIN);

    i2c_init(i2c1, I2C_BAUDRATE);
    // configure I2C0 for slave mode
    i2c_slave_init(i2c1, I2C_SLAVE_ADDRESS, &i2c_slave_handler);
}

int main() {
	stdio_init_all();
	setup_blink();
	setup_slave();

    blink();    // 最初に光らせる.
	while (true) {
		sleep_ms(500);
	}
}
