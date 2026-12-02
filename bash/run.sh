#! /bin/bash

out="bin"
srcs="*.c evt/*.c core/*.c ref/*.c utl/*.c tst-pub/*.c"

if [ -f "${out}" ]; then rm ${out} 
fi

# time gcc -O0 -g -Wall -Wextra -fsanitize=leak -fsanitize=address -fsanitize=undefined ${srcs} -o ${out}

time gcc -O0 -Wall -Wextra ${srcs} -o ${out}

echo -e "\n"

if [ -f "${out}" ]; then ./${out}
fi
