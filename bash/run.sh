#! /bin/bash

out="bin"
srcs="main.c evt/evt.c core/_evt.c ref/ref.c utl/*.c tst-pub/tst.c"

if [ -f "${out}" ]; then rm ${out} 
fi

# time gcc -O0 -g -Wall -Wextra -fsanitize=leak -fsanitize=address -fsanitize=undefined ${srcs} -o ${out}

time gcc -O0 -Wall -Wextra ${srcs} -o ${out}

echo -e "\n"

if [ -f "${out}" ]; then ./${out}
fi
