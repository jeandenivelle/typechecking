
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

   struct declaration
   {
      flavour flav;
      property precond;

      void print( std::ostream& out ) const;
   };


   struct signature
   {
      std::vector< declaration > argtypes;
      declaration restype; 

      signature( std::vector< declaration > argtypes,
                 declaration restype )
         : argtypes( std::move( argtypes )),
           restype( std::move( restype ))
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

