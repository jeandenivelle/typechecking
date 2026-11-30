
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

      identifier::multimap< fielddef > fields; 
      using field_iterator =
            identifier::multimap< fielddef > :: const_iterator;

      identifier::multimap< funcdef > functions; 
      using func_iterator = 
            identifier::multimap< funcdef > :: const_iterator;

      program( ) noexcept = default;
      program( const program& ) = default;
      program& operator = ( const program& ) = default;

      atm::state 
      run_automaton( const identifier& top, valorref& val ) const; 
      
      field_iterator 
      resolve( valorref& arg, field_iterator f1, field_iterator f2 ) const;
         // It should be that by doing ++ on f1, one eventually reaches f2.
         // f1, f2 are typically obtained by calling equal_range( ).
 
      valorref
      exec( program::func_iterator func, 
            std::vector< valorref > actual ) const;

      void print( std::ostream& out ) const; 
   };

}

#endif

