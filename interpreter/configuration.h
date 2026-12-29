
#ifndef INTERPRETER_CONFIGURATION_
#define INTERPRETER_CONFIGURATION_

#include <vector>
#include <iostream>

#include "program.h"

namespace interpreter
{

   // We use the built-in recursion of C++ for function calls. Because
   // of this, we have no stack. If we are ever going to compile
   // this language, we will do the same. We will compile into C.

   struct configuration
   {
      const program* prog;                  // Not owning! 
      const program::function_iterator func;    
      usercode::block_iterator blk;  
      size_t index; 

      std::vector< valorref > varstack;
      std::vector< data::tree > temporaries;
         // Should be cleared after every expression, same way as in C++.

      bool committed;    
         // When committed, failure is an error. 
      bool tracing;

      configuration( const program* prog, program::function_iterator func,
                     std::vector< valorref > inputs )
         : prog( prog ), 
           func( func ),
           blk( func -> second. get< usercode > ( ). blocks. find(0)),
           index(0), 
           varstack( std::move( inputs )), 
           tracing( false ) 
      { }  

      const instruction& getinstruction( ) const
         { return blk -> second. at( index ); }

      // valorref eval( const term& tm );
         // We are not const, because valorref may be a non-const reference to
         // a local variable.

      void print( std::ostream& out ) const;
   }; 

   valorref call( const program* prog, program::function_iterator func, 
                  std::vector< valorref > actual );


}

#endif

