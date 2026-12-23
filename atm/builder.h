
// A builder can only build set automata. There are almost
// no operations on tuple automata, so they don't need 
// a dedicated builder class. 

#ifndef ATM_BUILDER_
#define ATM_BUILDER_

#include <vector>
#include <iostream>
#include <concepts>

#include "state.h"

namespace atm
{

   struct builder
   {
      size_t nrstates;
         // 0 is always the entry point, and nrstates itself is
         // always the exit point. 
         // There can be no transitions from nrstates.

      struct transition
      {
         size_t from;
         state element;
         size_t to;

         transition( size_t from, state element, size_t to )
            : from( from ), element( element ), to( to )
         { } 

         template< std::invocable<size_t> F > 
         transition transformed( const F f ) const
            { return transition( f( from ), element, f( to )); }
      };

      struct epsilon
      {
         size_t from;
         size_t to;

         epsilon( size_t from, size_t to )
            : from( from ), to( to )
         { } 

         template< std::invocable<size_t> F >
         epsilon transformed( const F f ) const
            { return epsilon( f( from ), f( to )); } 
      };

      std::vector< transition > delta_set;
      std::vector< epsilon > delta_eps;


      // Default is the automaton that accepts the empty set:

      builder( ) noexcept 
         : nrstates(0)
      { }

      void addlinear( const std::vector< state > & symset, size_t nr );
         // If nr == 0, nothing changes.
         // If nr == 1, we will add one copy of *this, etc.

      void addcircular( const std::vector< state > & symset, size_t nr );
         // If nr == 0, then addcircular will not add a copy of *this, but
         // it will still add a circle with length 1.

      void printstate( std::ostream& out, size_t s ) const;
      void print( std::ostream& out ) const;

   private:
      void copy_delta( size_t delta_set_size, size_t delta_eps_size );

   };

   builder disjunction( const std::vector< builder > & disj );
      // Builds the disjunction.
      // (This is an example of a useless comment).

   builder product( const std::vector< builder > & prod );
      // It is concatenation, but it is more natural to view it as product.

   builder oneword( const std::vector< state > word ); 
}

#endif

