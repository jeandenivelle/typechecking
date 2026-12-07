
#ifndef INTERPRETER_PRIMITIVE_
#define INTERPRETER_PRIMITIVE_

#include <vector>
#include <iostream>

#include "basictypes.h"

namespace interpreter
{

   struct primitive
   {
      const valorref *impl( std::vector< valorref > );

      void print( std::ostream& out ) const; 
   };

   void conv2double( valorref& val );
   void conv2u64( valorref& val );
 
   void promote( std::vector< valorref > & args );
      // Using double > integer > u64, promote to the lowest
      // common type. 

   int compare( std::vector< valorref > args );

}

#endif

