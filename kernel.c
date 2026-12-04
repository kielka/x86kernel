#define IDT_SIZE 256

// Interrupt Descriptor Table
struct IDT_entry {
    unsigned short int offset_lowerbits;
    unsigned short int selector;
    unsigned char zero;
    unsigned char type_attr;
    unsigned short int offset_highterbits;
};

struct IDT_entry IDT[IDT_SIZE];

void idt_init(void) {
    unsigned long keyboard_address;
    unsigned long idt_address;
    unsigned long idt_ptr[2];

    keyboard_address = (unsigned long)keyboard_handler;
    IDT[0x21].offset_lowerbits = keyboard_address & 0xffff;;
    IDT[0x21].selector = 0x08;
    IDT[0x21].zero = 0;
    IDT[0x21].type_attr = 0x8e;
    IDT[0x21].offset_highterbits = (keyboard_address & 0xffff0000) >> 16;

    // Its vector offset. (ICW2)
    // How the PICs wired as master/slaves. (ICW3)
    // Gives additional information about the environment. (ICW4)

    // initialize both PIC at port 0x20 and 0xA0
    // icw1
    write_port(0x20 , 0x11);
    write_port(0xA0 , 0x11);

 /* In x86 we have to remap the PICs beyond 0x20 because
    Intel have designated the first 32 interrupts as reserved for cpu exceptions */
    // icw2
    write_port(0x21 , 0x20);
    write_port(0xA1 , 0x28);

    // icw3
    write_port(0x21 , 0x00);
    write_port(0xA1 , 0x00);

    // icwo4
    // set the lower most bit to tell the PICs we are running in the 80x86 mode
    write_port(0x21 , 0x01);
    write_port(0xA1 , 0x01);

    // masking the interrupts, all interrupts :)
    // fix later!
    write_port(0x21 , 0xff);
    write_port(0xA1 , 0xff);

    idt_address = (unsigned long)IDT;
    // lidt reads 6 bytes
    // 0-1 -> sizeof IDT table in bytes - 1
    idt_ptr[0] = (sizeof (struct IDT_entry) * IDT_SIZE) + ((idt_address & 0xffff) << 16);
    // addres of beggining of IDT
    idt_ptr[1] = idt_address >> 16 ;

    load_idt(idt_ptr);
}

void kb_init(void)
{
    // 0xFD is 11111101 => enables only IRQ1 <keyboard>
    write_port(0x21 , 0xFD);
}

void keyboard_handler_main(void) {
    unsigned char status;
    char keycode;

    write_port(0x20, 0x20);

    status = read_port(KEYBOARD_STATUS_PORT);

    if (status & 0x01) {
        keycode = read_port(KEYBOARD_DATA_PORT);
        if(keycode < 0)
            return;
        vidptr[current_loc++] = keyboard_map[keycode];
        vidptr[current_loc++] = 0x07;
    }
}

void kmain(void) {
    const char*str = "Hello, world";
    char *vidptr = (char*)0xb8000; // video memory biegins here
    unsigned int i = 0;
    unsigned int j = 0;

    // 25 lines of 80 columns; each element takes 2 bytes
    while (j < 80 * 25 * 2) {
        vidptr[j] = ' ';
        vidptr[j + 1] = 0x07;
        j = j + 2;
    }

    j = 0;

    while (str[j] != '\0') {
        vidptr[i] = str[j];

        // 0 - Black, 1 - Blue, 2 - Green, 3 - Cyan, 4 - Red, 5 - Magenta,
        // 6 - Brown, 7 - Light Grey,8 - Dark Grey, 9 - Light Blue, 10/a - Light Green,
        // 11/b - Light Cyan, 12/c - Light Red, 13/d - Light Magenta, 14/e - Light Brown, 15/f – White
        vidptr[i+1] = 0x04; // color of text
        ++j;
        i = i + 2;
    }
    return;
}