CC := cc
SRC := $(shell find . -type f -name "*.c")
INC := -I/usr/include
LIB = -L/usr/lib/x86_64-linux-gnu
CFLAGS := -lX11
OUT := x11app

$(OUT) : $(SRC)
	$(CC) $(SRC) $(INC) $(LIB) -o $(OUT) $(CFLAGS)

clean:
	rm -rf $(OUT)

