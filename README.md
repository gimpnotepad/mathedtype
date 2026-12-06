# mathedtype
A simple header-only C++20+ library providing special functions (such as ``popcnt``) in math types such as ```boost::multiprecision::cpp_int```.

It is under MIT or BSL-1.0 license.

<img src="https://img.shields.io/badge/License-MIT_OR_BSL--1.0-green" alt="License: MIT OR BSL-1.0" />

# How it works, example for umodulo
In C++, you have unsigned version of modulo (```%```), but what about unsigned modulo? 

compare this:

`auto signedver = -7 % 5; // -2`

`auto unsignedver = mathedtype::get_val(mathedtype::umodulo(-7, 5)); // 3`

I know that this code is soooooooo long, you should use `namespace mt = mathedtype;`

Here example:

```cpp
#include "mathedtype.hpp"
#include <iostream>
namespace mt = mathedtype;
int main() {
  std::cout << mt::get_val(mt::umodulo(-7, 5)) << "\n";
}
```

it returns 3.

Also, i made for `boost::multiprecision::cpp_int` own `popcnt` :)

Because `std::popcount` from `<bit>` doesn't support boost's numbers.
