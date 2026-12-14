#include <iostream>
#include "hypotenuse_rand.h"
int main(){ int a,b; if(!(std::cin>>a>>b)) return 1; std::cout<<my_lib::usual::hypotenuse(a,b)<<'\n'<<my_lib::randver::hypotenuse_rand(a,b)<<'\n'; }
