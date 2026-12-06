
#ifndef INTERPRETER_PRIMITIVE_
#define INTERPRETER_PRIMITIVE_

#include <vector>
#include <iostream>
#include <functional>

#include "basictypes.h"

namespace interpreter
{

   struct primitive
   {
      std::function< valorref( std::vector< valorref > ) > impl;

      void print( std::ostream& out ) const; 
   };

}

#endif

