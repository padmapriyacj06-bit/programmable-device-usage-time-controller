#include <reg52.h>

// LCD connections
#define lcd_data P2

// LCD control pins
sbit rs = P0^0;
sbit rw = P0^1;
sbit en = P0^2;

// Push button connections (active-low)
sbit BUTTON_1_MINUTE   = P1^0;
sbit BUTTON_10_MINUTES = P1^1;
sbit BUTTON_START      = P1^2;
sbit BUTTON_RESET      = P1^3;

// Relay connection (0 = ON, 1 = OFF)
sbit RELAY_PIN = P1^6;

// Global variables
unsigned char time_limit = 0;
unsigned int elapsed_seconds = 0;
bit device_running = 0;
unsigned int last_displayed_seconds = 0;
bit button_1_released = 1;
bit button_10_released = 1;
bit button_start_released = 1;
bit button_reset_released = 1;
unsigned int timer_tick = 0;

// Function prototypes
void lcd_init(void);
void cmd(unsigned char command);
void dat(unsigned char data_byte);
void show(unsigned char *string);
void lcd_delay(void);
void display_value(unsigned int number);
void update_lcd_digits_only(unsigned int number);
void delay_ms(unsigned int ms);
void init_system(void);
void start_device(void);
void init_timers(void);
void check_buttons(void);

// Timer 0 Interrupt Service Routine (50 ms tick @ 11.0592 MHz)
void timer0_isr(void) interrupt 1 {
    TH0 = 0x4C;
    TL0 = 0x00;

    timer_tick++;

    if (timer_tick >= 20 && device_running) {
        timer_tick = 0;
        elapsed_seconds++;

        if (elapsed_seconds >= (time_limit * 60)) {
            device_running = 0;
            RELAY_PIN = 1;
            TR0 = 0;
            cmd(0x01);
            cmd(0x80);
            show("  Time's Up!  ");
            cmd(0xC0);
            show("Device Disabled");
        } else {
            update_lcd_digits_only(elapsed_seconds);
        }
    }
}

// Main Function
void main(void) {
    init_system();
    while (1) {
        check_buttons();
        delay_ms(10);
    }
}

// Button Handling
void check_buttons(void) {
    if (BUTTON_1_MINUTE == 0 && button_1_released && !device_running) {
        delay_ms(20);
        if (BUTTON_1_MINUTE == 0) {
            if (time_limit < 99) time_limit++;
            display_value(time_limit);
            button_1_released = 0;
        }
    } else if (BUTTON_1_MINUTE == 1) {
        button_1_released = 1;
    }

    if (BUTTON_10_MINUTES == 0 && button_10_released && !device_running) {
        delay_ms(20);
        if (BUTTON_10_MINUTES == 0) {
            if (time_limit <= 89) time_limit += 10;
            display_value(time_limit);
            button_10_released = 0;
        }
    } else if (BUTTON_10_MINUTES == 1) {
        button_10_released = 1;
    }

    if (BUTTON_START == 0 && button_start_released && !device_running) {
        delay_ms(20);
        if (BUTTON_START == 0) {
            start_device();
            button_start_released = 0;
        }
    } else if (BUTTON_START == 1) {
        button_start_released = 1;
    }

    if (BUTTON_RESET == 0 && button_reset_released) {
        delay_ms(20);
        if (BUTTON_RESET == 0) {
            time_limit = 0;
            elapsed_seconds = 0;
            device_running = 0;
            timer_tick = 0;
            RELAY_PIN = 1;
            TR0 = 0;
            display_value(time_limit);
            button_reset_released = 0;
        }
    } else if (BUTTON_RESET == 1) {
        button_reset_released = 1;
    }
}

// System Initialization
void init_system(void) {
    P0 = 0x00;
    P1 = 0x02;
    P2 = 0x00;
    P1 |= 0x0F;
    RELAY_PIN = 1;

    time_limit = 0;
    elapsed_seconds = 0;
    last_displayed_seconds = 0;
    device_running = 0;
    timer_tick = 0;

    init_timers();
    lcd_init();
    display_value(time_limit);
}

// Timer Initialization
void init_timers(void) {
    TMOD = 0x01;
    TH0 = 0x4C;
    TL0 = 0x00;
    ET0 = 1;
    EA = 1;
    TR0 = 0;
}

// LCD Initialization
void lcd_init(void) {
    cmd(0x38);
    cmd(0x0E);
    cmd(0x01);
    cmd(0x06);
    cmd(0x0C);
    cmd(0x80);
}

// LCD Commands
void cmd(unsigned char command) {
    lcd_data = command;
    rs = 0;
    rw = 0;
    en = 1;
    lcd_delay();
    en = 0;
}

void dat(unsigned char data_byte) {
    lcd_data = data_byte;
    rs = 1;
    rw = 0;
    en = 1;
    lcd_delay();
    en = 0;
}

void show(unsigned char *string) {
    while (*string) {
        dat(*string++);
    }
}

void lcd_delay(void) {
    unsigned int i;
    for (i = 0; i < 6000; i++);
}

// Display Functions
void display_value(unsigned int number) {
    unsigned char buffer[16];
    cmd(0x01);

    cmd(0x80);
    show("Device Timer");
    cmd(0xC0);

    buffer[0] = 'L';
    buffer[1] = 'i';
    buffer[2] = 'm';
    buffer[3] = 'i';
    buffer[4] = 't';
    buffer[5] = ':';
    buffer[6] = ' ';
    buffer[7] = number / 10 + '0';
    buffer[8] = number % 10 + '0';
    buffer[9] = ' ';
    buffer[10] = 'M';
    buffer[11] = 'i';
    buffer[12] = 'n';
    buffer[13] = 's';
    buffer[14] = '\0';

    show(buffer);
}

// Reconstructed helper: updates elapsed MM:SS on LCD row 1 without clearing display
void update_lcd_digits_only(unsigned int number) {
    unsigned int mins = number / 60;
    unsigned int secs = number % 60;

    if (number == last_displayed_seconds) return;
    last_displayed_seconds = number;

    cmd(0x80);
    show("Elapsed: ");
    dat((mins / 10) + '0');
    dat((mins % 10) + '0');
    dat(':');
    dat((secs / 10) + '0');
    dat((secs % 10) + '0');
    show("  ");
}

// Reconstructed helper: approximate millisecond software delay (@ 11.0592 MHz)
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for (i = 0; i < ms; i++) {
        for (j = 0; j < 112; j++);
    }
}

// Start Device
void start_device(void) {
    if (time_limit == 0) return;
    elapsed_seconds = 0;
    last_displayed_seconds = 0;
    timer_tick = 0;
    device_running = 1;
    RELAY_PIN = 0;
    display_value(time_limit);
    TR0 = 1;
}
