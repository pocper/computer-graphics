INC  = -I "./"
INC += -I "../lib/WinBGIm-64/libbgi/include"

LIBS = -L "../lib/WinBGIm-64/libbgi"

CFLAGS = -g -Os
LDFLAGS = -lbgi -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32

SRC = $(wildcard ./*.cpp)
FILE_EXCULDE = 
SRC_EXCULDE = $(filter-out $(FILE_EXCULDE), $(SRC))
OBJ = $(addsuffix .o,$(basename $(SRC_EXCULDE)))

main.exe:$(OBJ)
	@g++ $^ $(LIBS) $(LDFLAGS) -o $@
	@main.exe

%.o:%.cpp
	@g++ -c $< $(INC) $(CFLAGS) -o $@

.PHONY: cls

cls:
	@rm -f *.o *exe
