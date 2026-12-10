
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
      std::vector< std::string > parnames;
         // Names of the parameters.

      usercode( std::vector< std::string > parnames ) 
         : parnames( std::move( parnames ))
      { }

      usercode( ) = delete;
      usercode( usercode&& ) noexcept = default;
      usercode& operator = ( usercode&& ) noexcept = default;

      std::map< size_t, block > code;
      using block_iterator = std::map< size_t, block > :: const_iterator;
      using iterator = std::map< size_t, block > :: const_iterator;
         // Start is always at #0.
 
      void print( std::ostream& out ) const;
   };
}

#endif

