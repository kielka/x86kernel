
// Interrupt Descriptor Table
struct IDT_entry {
    unsigned short int offset_lowerbits;
    unsigned short int selector;
    unsigned char zero;
    unsigned char type_attr;
    unsigned short int offset_highterbits;
};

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