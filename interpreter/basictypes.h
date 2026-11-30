
#ifndef INTERPRETER_BASICTYPES_
#define INTERPRETER_BASICTYPES_

#include <optional>
#include <string>
#include <iostream>

#include "identifier.h"
#include "data/tree.h"

#include "atm/state.h"

namespace interpreter
{
   enum flavour { flav_val, flav_constval, flav_ref, flav_constref };
   const char* getcstring( flavour );

   inline 
   std::ostream& operator << ( std::ostream& out, flavour flav )
      { out << getcstring( flav ); return out; }


   struct valorref
   {
      flavour flav;
      std::optional< data::tree > val;     // Exists when we are flav_val. 

      const data::tree* pntr; 
         // We don't bother to put pntr in an optional, because
         // it's not owning. Managing the constness is a real problem. 

      identifier::map< atm::state > cached;
         // If we run an automaton on the value, we remember the resulting
         // state, for the case we need it again. 

      valorref( flavour flav, data::tree tr )
         : flav( flav_val ),
           val( std::move( tr )),
           pntr( nullptr )
      { 
         if( flav != flav_val && flav != flav_constval )
            throw std::logic_error( "need value flavour" );
      }

      valorref( flavour flav, const data::tree* tr )
         : flav( flav ),
           pntr( tr )
      {
         if( flav != flav_ref && flav != flav_constref )
            throw std::logic_error( "need reference flavour" );
      }

      valorref( valorref&& ) noexcept = default;
      valorref& operator = ( valorref&& ) noexcept = default;
         // We really don't want uncontrolled copying.

      valorref makereference( );

      const data::tree* thepointer( ) const; 
      data::tree* thepointer( );
 
      void print( std::ostream& out ) const;
   };


   struct property
   {
      identifier automaton;
      identifier label;

      void print( std::ostream& out ) const
         { out << "run " << automaton << " for " << label; } 
   };


   struct declaration
   {
      flavour flav;
      bool isfixed;
      property precond; 

      void print( std::ostream& out ) const;
   };

}

#endif

