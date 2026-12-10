
#ifndef INTERPRETER_PROGRAM_
#define INTERPRETER_PROGRAM_

#include <vector>
#include <variant>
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

#if 0
   // Needed for procedures, but not for functions.

   struct parameter
   {
      direction dir; 
      property precond;

      void print( std::ostream& out ) const;
   };
#endif

   struct function
   {
      std::vector< property > precond;
      flavour resflav;
      property resprop;

      // The result does not play a role in the
      // interpreter, but it may be needed for static type checking or
      // compiling.

      std::variant< primitive, usercode > impl;

      template< typename T > bool has( ) const
         { return std::holds_alternative<T> ( impl ); }

      template< typename T > const T& get( ) const
         { return std::get<T> ( impl ); } 
      
      function( std::vector< property > precond,
                flavour resflav, property resprop,
                usercode code )
         : precond( std::move( precond )),
           resflav( resflav ),
           resprop( std::move( resprop )),
           impl( std::move( code ))
      { } 
      
 
      function( std::vector< property > precond,
                flavour resflav, property resprop,
                primitive prim )
         : precond( std::move( precond )),
           resflav( resflav ),
           resprop( std::move( resprop )),
           impl( std::move( prim ))
      { }

      void print( std::ostream& out ) const; 
   };


   struct program
   {
      identifier::map< atm::evaluator > automata;

      std::multimap< identifier, fielddef > fields;
      using field_iterator =
         std::multimap< identifier, fielddef > :: const_iterator;

      std::multimap< identifier, function > functions;
      using function_iterator = 
         std::multimap< identifier, function > :: const_iterator;

      program( ) noexcept = default;
      program( const program& ) = default;
      program& operator = ( const program& ) = default;

      void insert( identifier name, fielddef fld )
         { fields. emplace( name, std::move( fld )); }
 
      void insert( identifier name, function func ) 
         { functions. emplace( name, std::move( func )); } 

      void print( std::ostream& out ) const; 
   };

}

#endif

