all:
	@echo "test, lib, clean"

test: lib 
	build/test_phobos2390_tri
	
lib:
	@mkdir -p build
	@cd build; cmake ..
	@cd build; make

demo: lib                                                                 
	build/demo '(1,2,2)' '(2,1,3)' '(3,2,1)'
	build/demo '(-3,-2,6.0)' '(-2,1,8.0)' '(4,2,1)'
	build/demo '(-1,-2,2)' '(-2,1,3)' '(3,-2,1)'
	build/demo '(-3,1,6.0)' '(-1,2,8.0)' '(4,2,1)'

walk_demo: lib
	build/walking_demo '(-3,1,6.0)' '(-1,2,8.0)' '(4,2,1)'

clean:
	@rm -rf build
