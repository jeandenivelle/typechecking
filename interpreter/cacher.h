
#ifndef INTERPRETER_CACHER_
#define INTERPRETER_CACHER_

#include <unordered_map>
#include <iostream>

#include "program.h"

namespace interpreter
{
   // rename into statecacher or runcacher?
 
   struct cacher
   {
      const program* prog;
      identifier::map< std::unordered_map< const data::tree* , atm::state >> finalstates;
         // Running automaton with given name on tree results in state.

      cacher( const program* prog ) noexcept
         : prog( prog )
      { } 

      bool state_accepts( const property& prop, atm::state q ) const
      {
         return prog -> automata. at( prop. automaton ). 
                   accept. at(q). contains( prop. label );
      }

      bool has( const data::tree* tr, const property& prop )
      {
         std::cout << *tr << " has " << prop << "\n";
         auto id = finalstates. find( prop. automaton );
         if( id != finalstates. end( ))
         {
            auto fin = id -> second. find( tr );
            if( fin != id -> second. end( ))
               return state_accepts( prop, fin -> second );
         }
         auto qfinal = prog -> automata. at( prop. automaton ). run( *tr ); 
         std::cout << "qfinal = " << qfinal << "\n";
         finalstates[ prop. automaton ][ tr ] = qfinal; 
         return state_accepts( prop, qfinal );
      }

      void print( std::ostream& out ) const
      {
         for( const auto& s : finalstates )
            for( const auto& t : s. second )
               out << s. first << " " << t. first << " -> " << t. second << "\n";
      }

   };

}

#endif

