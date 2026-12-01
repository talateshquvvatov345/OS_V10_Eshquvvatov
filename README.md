# Operatsion tizimlar: 1 va 2-topshiriqlar (10-variant)

Eshquvvatov Tal'atjon, CAL001-2

## 1-topshiriq

```bash
cd 1-topshiriq

# A qism
gcc -E hello.c -o hello.i
gcc -S hello.i -o hello.s
gcc -c hello.s -o hello.o
gcc hello.o -o hello
./hello

# B qism, 1-masala
gcc -Wall -Wextra sanoq.c -o sanoq
./sanoq

# B qism, 2-masala (pointerlar)
gcc -Wall -Wextra sanoq_pointer.c -o sanoq_pointer
./sanoq_pointer
```

Manfiy sonlar 32 bitli qo'shimcha kod ko'rinishida chiqadi.

## 2-topshiriq

Massivdagi juft va toq sonlarni ikkita yangi dinamik massivga ajratish.

```bash
cd 2-topshiriq
gcc -Wall -Wextra -g juft_toq.c -o main
./main
valgrind --leak-check=full ./main
```

Valgrind natijasi: `2-topshiriq/valgrind.txt`
