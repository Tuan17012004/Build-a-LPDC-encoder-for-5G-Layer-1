CC      = gcc
CFLAGS  = -Wall -Wextra -O2
TARGET  = ldpc_test

SRCS    = main.c          \
          crc.c           \
          bg_select.c     \
          tb_crc.c        \
          cb_params.c     \
          ldpc_encoder.c  \
          lifting_table.c \
          basegraph.c     \
          coding_rate.c   \
          tbs_reader.c

OBJS    = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

# Cac object dung chung (khong co main.c)
LIB_OBJS = crc.o bg_select.o tb_crc.o cb_params.o ldpc_encoder.o \
           lifting_table.o basegraph.o coding_rate.o tbs_reader.o

test_pdf: test_pdf.o $(LIB_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	del /F /Q $(OBJS) test_pdf.o $(TARGET).exe test_pdf.exe 2>nul || exit 0

.PHONY: all clean test_pdf
