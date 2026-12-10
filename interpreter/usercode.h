
#ifndef INTERPRETER_USERCODE_
#define INTERPRETER_USERCODE_

#include <vector>
#include <iostream>
#include <map>

#include "block.h"

namespace interpreter
{

   struct usercode 
   {
      usercode( ) noexcept = default; 
      usercode( usercode&& ) noexcept = default;
      usercode& operator = ( usercode&& ) noexcept = default;

      // Start is always at block 0:

      std::map< size_t, block > blocks;
      using block_iterator = std::map< size_t, block > :: const_iterator;
      using iterator = std::map< size_t, block > :: const_iterator;

      void print( std::ostream& out ) const;
   };
}

#endif

