MAKE_DIR1 = as_4_1_server/build
MAKE_DIR2 = as_4_1_client/build
QUITE = @

all : make1 make2

make1 :
	$(QUITE)cd $(MAKE_DIR1) ; make

make2 :
	$(QUITE)cd $(MAKE_DIR2) ; make

clean :
	$(QUITE)cd $(MAKE_DIR1) ; make clean
	$(QUITE)cd $(MAKE_DIR2) ; make clean
