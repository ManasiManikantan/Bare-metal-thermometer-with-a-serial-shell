#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#define BUFF_SIZE 100

typedef struct RingBuff{
 volatile unsigned char *rd_ptr;
 volatile unsigned char *wr_ptr;
 volatile unsigned char buffer[BUFF_SIZE];
 bool full;

} RingBuff;

unsigned char readingNewChar(RingBuff* rb){

   unsigned char data = 0;

    if(rb->full || (rb->rd_ptr != rb->wr_ptr)){
        data = *(rb->rd_ptr);
        rb->rd_ptr++;
        rb->full = false;

    }
    if(rb->rd_ptr > &(rb->buffer[BUFF_SIZE -1])){
        rb->rd_ptr = rb->buffer;
    }

    return (data);
};


void writeNewChar(RingBuff* rb, char newChar){


    if(rb->full){
        rb->rd_ptr = rb->wr_ptr +1 ;
    }

    *(rb ->wr_ptr) = newChar;
    rb->wr_ptr++;

    if(rb->wr_ptr > &(rb->buffer[BUFF_SIZE - 1])){
        rb->wr_ptr = rb->buffer;
        
    }

     if(rb->rd_ptr > &(rb->buffer[BUFF_SIZE - 1])){
        rb->rd_ptr = rb->buffer;
    }

    if(rb->rd_ptr == rb->wr_ptr){
        rb->full = true;
    }


};

RingBuff* ringBufferinit(){
    RingBuff* rb = malloc(sizeof(RingBuff));
    rb->rd_ptr = rb->buffer;
    rb->wr_ptr = rb->buffer;
    memset(rb->buffer,0, BUFF_SIZE);
    return rb;
}


void ringBuffFree(RingBuff* rb){
    free(rb);
}


int ringbuf_space(RingBuff* rb){
    int space = 0;
    if(rb->full){
        return space;
    }
    else{
        if(rb->wr_ptr > rb->rd_ptr){
            space =  (&(rb->buffer[BUFF_SIZE]) - rb->wr_ptr) + (rb->rd_ptr - rb->buffer);
        }
        else{
            space = rb->rd_ptr - rb->wr_ptr;
        }
    }

    return space;

}



int main(){




    return 0;
}