
#ifndef INTERPRETER_PROGRAM_
#define INTERPRETER_PROGRAM_

#include <vector>
#include <map>

#include "identifier.h" 
#include "funcdef.h"
#include "fielddef.h"

#include "atm/evaluator.h"

namespace interpreter
{

   struct program
   {

      identifier::map< atm::evaluator > automata;

      // Before, we used multimap, and the different values for a given
      // identifier were the overload candidates.
      // Now we use a different approach:
      // We use a map, and an overload candidate is any identifier
      // that extends the identifier that we are looking for.
      // If the code contains F, then every identifier of 
      // form F :: E1 :: ... :: En, including F itself, is a candidate.

      std::map< identifier, fielddef > fields; 
      using field_iterator =
            std::map< identifier, fielddef > :: const_iterator;

      std::map< identifier, usercode > userfuncs; 
      using userfunc_iterator = 
            std::map< identifier, usercode > :: const_iterator;

      std::map< identifier, primitive > primfunc;
      using primfunc_iterator =
            std::map< identifier, primitive > :: const_iterator;

      program( ) noexcept = default;
      program( const program& ) = default;
      program& operator = ( const program& ) = default;

      atm::state 
      run_automaton( const identifier& top, valorref& val ) const; 
      
      field_iterator resolve( valorref& arg, const identifier& fld ) const;
         // It should be that by doing ++ on f1, one eventually reaches f2.
         // f1, f2 are typically obtained by calling equal_range( ).
 
      void print( std::ostream& out ) const; 
   };

}

#endif

