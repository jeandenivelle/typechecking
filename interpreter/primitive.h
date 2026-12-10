
#ifndef INTERPRETER_PRIMITIVE_
#define INTERPRETER_PRIMITIVE_

#include <vector>
#include <iostream>

#include "valorref.h"

namespace interpreter
{

   struct primitive
   {
      using pntr = 
      valorref (*) ( std::vector< valorref >, size_t );

      const pntr impl;
      size_t index;


      primitive( const pntr impl, size_t index = 0 )
         : impl( impl ), index( index )
      { }

      primitive( ) = delete;
      primitive( primitive&& ) noexcept = default;
      primitive& operator = ( primitive&& ) noexcept = default;

      valorref apply( std::vector< valorref > args, size_t ind ) const
         { return impl( std::move( args ), ind ); }

      void print( std::ostream& out ) const; 
   };

   void conv2u64( valorref& val );
   void conv2integer( valorref& val );
   void conv2double( valorref& val );

   bool wider( data::selector sel1, data::selector sel2 );
      // True if sel1 is wider than sel2, implying that we should
      // promote to sel1.
 
   void promote( std::vector< valorref > & args );
      // Using double > integer > u64, promote to the narrowest
      // wider type.

   int compare( std::vector< valorref > args );

   valorref prim_add( std::vector< valorref > args, size_t ind );
   valorref prim_sub( std::vector< valorref > args, size_t ind );

   valorref prim_lt( std::vector< valorref > args, size_t ind );

   valorref prim_size( std::vector< valorref > args, size_t ind );
      // ind is the index of the tuple.
}

#endif

