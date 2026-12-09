
#include <vector>

#include "valorref.h"
#include "property.h"


namespace interpreter
{

   struct candidate
   {
      std::vector< property > precond;
      identifier fullname;
   };

   struct overloadset
   {
      std::vector< identifier::map< atm::state >> cached;
         // For each parameter, we cache runs of the automata, for in case
         // we have to redo them.
 
      std::vector< candidate > candidates;
         // This means that every candidate has a name, even the primitive ones.
         // Now that is fundamentally inefficient, but we are doing
         // a feasibility study, not creating an efficient implementation. 

      size_t size( ) const { return candidates. size( ); }

   };
}

