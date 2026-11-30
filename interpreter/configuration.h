
#ifndef INTERPRETER_CONFIGURATION_
#define INTERPRETER_CONFIGURATION_

#include "program.h"

namespace interpreter
{

   // We use the C++ recursion for function calls. Because
   // of this, we have no stack. I we are ever going to compile
   // this language, we will do the same. We will compile into C.

   struct configuration
   {
      const program* prog;                  // Not owning! 
      program::func_iterator func;          // Apart from this, we have 
      funcdef::block_iterator blk;          // two iterators.
      size_t index; 

      std::unordered_map< std::string, valorref > variables;
      bool tracing;

      configuration( const program* prog, program::func_iterator func )
         : prog( prog ), 
           func( func ),
           blk( func -> second. body. find(0)), 
           index(0), tracing( false ) 
      { }  

      const instruction& getinstruction( ) const
         { return blk -> second. at( index ); }

      valorref eval( const term& tm );
         // We are not const, because valorref may be a non-const reference to
         // a local variable.

      void print( std::ostream& out ) const;

   }; 
       
}

#endif

