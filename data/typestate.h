
#ifndef DATA_TYPESTATE_
#define DATA_TYPESTATE_

#include "atm/state.h"
#include "identifier.h"

namespace data
{
   struct typestate
   {
      identifier maintype;
      atm::state q;

      void print( std::ostream& out ) const; 
   };
}

#endif

