## VECTLAB - Version 2.0: October 31st, 2025
A rudamentary vector-based calculator, designed with Linux functionality.
Building the program via the included `MAKEFILE`
`/$ make`
And run the program with `/$./vectlab.out`

#### Operations
To assign a vector, format it with a name and its values after an equal sign:
`NAME = VAL_X VAL_Y VAL_Z`

After defining vectors, you can do the following operations with them
- Addition: `+`
- Subtraction: `-`
- Scalar multiplication: `NAME * VAL`
- Cross-product `x`
- Dot product (Scalar return) `NAME * NAME`

#### Functions
- **Delete** vectors via `delete NAME`
- **Clear** all vectors via `clear`
- **Save** with `save FILE_PATH.TYPE`
- **Load** via `load FILE_PATH.TYPE`
- Display a vector `NAME`
- See all your vectors `list`

#### Memory
This program utilizes a linked list to keep memory dynamic. You are able to overwrite defined vectors, and create an infinite amount of new vectors, memory allowing. The only restriction on vector names is any function names (`list, save, load, etc`), and vectors starting with numbers. Quitting the program via the included `quit` function is *memory safe*.