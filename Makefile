# Generate object files from all .c files
OBJ = $(patsubst %.c, %.o, $(wildcard *.c))

# Target executable
apc.exe : $(OBJ)
	# Link all object files to create executable
	gcc -o $@ $^

# Rule to create .o file from .c file
%.o : %.c
	# Compile source file into object file
	gcc -c $<

# Remove generated files
clean:
	rm *.o *.exe