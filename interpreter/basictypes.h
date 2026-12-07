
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

   inline std::ostream& operator << ( std::ostream& out, flavour flav )
      { out << getcstring( flav ); return out; }


   struct valorref
   {
      flavour flav;
      std::optional< data::tree > val;     // Exists when we are flav_val. 

      const data::tree* pntr; 
         // We don't bother to put pntr in an optional, because
         // it's not owning. 

      valorref( flavour flav, data::tree tr )
         : flav( flav ),
           val( std::move( tr )),
           pntr( nullptr )
      { 
         if( flav != flav_val && flav != flav_constval )
            throw std::logic_error( "value constructor needs value flavour" );
      }

      valorref( flavour flav, const data::tree* tr )
         : flav( flav ),
           pntr( tr )
      {
         if( flav != flav_ref && flav != flav_constref )
            throw std::logic_error( "ref constructor needs reference flavour" );
      }

      valorref( valorref&& ) noexcept = default;
      valorref& operator = ( valorref&& ) noexcept = default;
         // We really don't want uncontrolled copying.

      const data::tree* aspointer( ) const; 
      data::tree* aspointer( );


      data::selector sel( ) const { return aspointer( ) -> sel( ); }

      usel view_sel( ) const
         { return aspointer( ) -> view_selector( ). val( ); } 

      char view_char( ) const
         { return aspointer( ) -> view_char( ). val( ); }

      uint64_t view_u64( ) const 
         { return aspointer( ) -> view_u64( ). val( ); }

      bigint view_integer( ) const
         { return aspointer( ) -> view_integer( ). val( ); }

      double view_double( ) const
         { return aspointer( ) -> view_double( ). val( ); }
 
      void print( std::ostream& out ) const;
   };


   struct property
   {
      identifier automaton;
      identifier label;

      void print( std::ostream& out ) const
         { out << "automaton " << automaton << " requires label " << label; } 
   };

}

#endif

