
#ifndef INTERPRETER_PROPERTY_
#define INTERPRETER_PROPERTY_

#include <iostream>

#include "identifier.h"

namespace interpreter
{

   struct property
   {
      identifier automaton;
      identifier label;

      void print( std::ostream& out ) const
         { out << "automaton " << automaton << " requires label " << label; }
   };

}

#endif

