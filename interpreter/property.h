
#ifndef INTERPRETER_PROPERTY_
#define INTERPRETER_PROPERTY_

#include <iostream>

#include "identifier.h"

namespace interpreter
{

   struct property
   {
      identifier maintype; 
         // This is the name of a main (unrefined) type. 
         // In the program, types are mapped to deterministic automata.
         // Every data tree has a type, and a state in the
         // automaton of this type. 

      identifier subtype;
         // A subtype is defined by a subset of the states of the 
         // automaton for the type.

      void print( std::ostream& out ) const
         { out << "subtype " << subtype << " of type " << maintype; }
   };

}

#endif

