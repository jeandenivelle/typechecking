
#ifndef INTERPRETER_FUNCDEF_
#define INTERPRETER_FUNCDEF_

#include <vector>
#include <iostream>
#include <map>
#include <functional>

#include "identifier.h"
#include "basictypes.h"
#include "block.h"

namespace interpreter
{

   struct declaration
   {
      flavour flav;
      property precond;

      void print( std::ostream& out ) const;
   };


   struct funcdef
   {
      std::vector< declaration > parameters;
      declaration result;
         // Not really needed for the interpreter.

      funcdef( std::vector< declaration > parameters,
               flavour resultflav, const property& resultprop )
         : parameters( std::move( parameters )),
           result( resultflav, resultprop ) 
      { }

      funcdef( ) = delete;
      funcdef( funcdef&& ) noexcept = default;
      funcdef& operator = ( funcdef&& ) noexcept = default;

      virtual void print( std::ostream& out ) const = 0;
      virtual ~funcdef( ) = default;
   };


   struct primitive : public funcdef
   {
      std::function< valorref( std::vector< valorref > ) > impl;

      void print( std::ostream& out ) const override; 
   };


   struct usercode : public funcdef
   { 
      std::vector< std::string > parnames;
         // Names of the parameters.

      usercode( ) = delete;
      usercode( usercode&& ) = default;
      usercode& operator = ( usercode&& ) = default;

      usercode( flavour resultflav, const property& resultprop )
         : funcdef( { }, resultflav, resultprop )
      { } 

       
      std::map< size_t, block > code;
      using block_iterator = std::map< size_t, block > :: const_iterator;
      using iterator = std::map< size_t, block > :: iterator;
         // Start is always at #0.
 
      void 
      addparameter( const std::string& name, 
                    flavour flav, const property& prop );
                         
      void print( std::ostream& out ) const override;
   };
}

#endif

