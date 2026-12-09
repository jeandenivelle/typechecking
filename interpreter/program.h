
#ifndef INTERPRETER_PROGRAM_
#define INTERPRETER_PROGRAM_

#include <vector>
#include <map>

#include "identifier.h" 
#include "fielddef.h"
#include "primitive.h"
#include "usercode.h"
#include "atm/evaluator.h"

namespace interpreter
{

   enum direction { dir_in, dir_both, dir_out };

   const char* getcstring( direction dir );

   inline std::ostream& operator << ( std::ostream& out, direction dir )
   {
      out << getcstring( dir );
      return out;
   }


   struct parameter
   {
      direction dir; 
      property precond;

      void print( std::ostream& out ) const;
   };


   struct signature
   {
      std::vector< parameter > pars;

      flavour resflav;
      property resprop;

      // The result does not play a role in the
      // interpreter, but it may be needed for static type checking or
      // compiling.
 
      signature( std::vector< parameter > pars,
                 flavour resflav, property resprop )
         : pars( std::move( pars )),
           resflav( resflav ),
           resprop( std::move( resprop ))
      { }

      void print( std::ostream& out ) const; 
   };


   struct program
   {
      identifier::map< atm::evaluator > automata;

      identifier::map< std::vector< fielddef >> fields;

      identifier::map< std::vector< signature >> signatures;

      identifier::map< 
            std::unordered_map< size_t, usercode >> userfuncs; 
      identifier::map< 
            std::unordered_map< size_t, primitive >> primfuncs;

      program( ) noexcept = default;
      program( const program& ) = default;
      program& operator = ( const program& ) = default;

      void insert( identifier name, fielddef fld );
      void insert( identifier name, signature sig, primitive prim );
      void insert( identifier name, signature sig, usercode code );

      void print( std::ostream& out ) const; 
   };

}

#endif

