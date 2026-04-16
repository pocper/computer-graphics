
INC  = -I "./"
INC += -I "../lib/WinBGIm-64/libbgi/include"
INC	+= -I "../lib/eigen/"

LIBS = -L "../lib/WinBGIm-64/libbgi"

CFLAGS = -g -O1 
LDFLAGS = -lbgi  -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32

all:main.exe

SRC = $(wildcard ./*.cpp)
FILE_EXCULDE = 
SRC_EXCULDE = $(filter-out $(FILE_EXCULDE), $(SRC))
OBJ = $(addsuffix .o,$(basename $(SRC_EXCULDE)))

main.exe:$(OBJ)
	@g++ $^ $(LIBS) $(LDFLAGS) -o $@
	@rm -f *.o
	@echo Complete Link!
	@echo Opening $@.exe...
	@main.exe

%.o:%.cpp
	@g++ $< -c $(INC)

.PHONY: cls

cls:
	@ rm -f *.o  *exe