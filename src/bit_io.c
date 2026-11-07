//
// Implementation of bit-buffer mechanics to pack and unpack bits into standard bytes for file I/O.
//
#include <stdlib.h>

#include "bit_io.h"



int bit_writer_init(BitWriter* writer, FILE* file) {
    if (writer==NULL || file==NULL) {
        return 1;
    }

    writer->file=file;
    writer->bit_count=0;
    writer->byte_total=0;
    writer->buffer=0;

    return 0;
}

int bit_writer_write_bit(BitWriter* writer, uint8_t bit) {
    if (!writer || !writer->file) {
        return 1;
    }

    writer->buffer = (writer->buffer << 1) | (bit & 1);
    writer->bit_count++;

    if (writer->bit_count == 8) {
        if (fputc(writer->buffer, writer->file) == EOF) {
            return 1;
        }
        writer->buffer = 0;
        writer->bit_count = 0;
        writer->byte_total++;
    }

    return 0;
}

int bit_writer_write_code(BitWriter* writer, const char* code) {
    if (!writer || !writer->file || !code) {
        return 1;
    }

    int i=0;

    while (code[i]!='\0') {
        int bit=code[i]-'0';
        if (bit_writer_write_bit(writer, bit)) {
            return 1;
        }
        i++;
    }

    return 0;
}

int bit_writer_flush(BitWriter* writer) {
    if (!writer || !writer->file) {
        return 1;
    }

    if (writer->bit_count==0) {
        return 0;
    }

    while (writer->bit_count<8) {
        writer->buffer = (writer->buffer << 1);
        writer->bit_count++;
    }

    if (fputc(writer->buffer, writer->file) == EOF) {
        return 1;
    }
    writer->buffer = 0;
    writer->bit_count = 0;
    writer->byte_total++;

    return 0;

}


int bit_reader_init(BitReader* reader, FILE* file) {
    if (reader==NULL || file==NULL) {
        return 1;
    }
    reader->file=file;
    reader->bit_count=0;
    reader->buffer=0;

    return 0;
}

int bit_reader_read_bit(BitReader* reader, uint8_t* bit) {
    if (!reader || !reader->file || !bit) {
        return 1;
    }

    if (reader->bit_count==0) {
        int byte_read = fgetc(reader->file);
        if (byte_read == EOF) {
            return 1;
        }
        reader->buffer = (uint8_t)byte_read;
        reader->bit_count = 8;
    }

    reader->bit_count--;
    *bit=(reader->buffer >> reader->bit_count) & 1;

    return 0;

}