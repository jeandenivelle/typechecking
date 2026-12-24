
// Written by Tatyana Korotkova, Dina Muktubayeva, and Hans de Nivelle
// March-June 2021. Part of the EASY project.

#ifndef PARSING_TOKENIZER_
#define PARSING_TOKENIZER_ 

#include <iostream>
#include <string>

#include "lexing2023/includes.h"

#include "symbol.h"
#include "location.h"

namespace parsing
{

   struct tokenizer
   {
      enum state  
      { 
         state_start, state_scanning, state_out, state_eof, state_error 
      };	

      static const char* getstring( state );

      static lexing::classifier< char, symbolval > build_classifier( );

      std::pair< state, unsigned int > currentstate;
      lexing::filereader inp; 

      std::string indentation;
      std::vector< size_t > levels;

      size_t parentheses;
      size_t remaining; 

      tokenizer( lexing::filereader&& inp )
         : currentstate( state_start, 0 ),
           inp( std::move( inp )) 
      { }

      std::pair< symbolval, size_t > read_indentation( );
         // Read a (possibly zero length) sequence of spaces and TABs
         // from inp. Usual whitespace allows more characters, but
         // we allow only whitespace that stays on the same line.

      std::pair< symbolval, size_t > try_flat_comment( );
         // Starts with ## and extends to end of line.
         // If we see a comment, we commit to it.

      std::pair< symbolval, size_t > try_nested_comment( ); 
         // Comment of form  <# ... #> , which can be nested.
         // If we see a comment, we commit to it.

      std::pair< symbolval, size_t > try_comment( );
         // Try either type.

      void commit_indentation( size_t len );
         // Commit to the indentation that is curently in
         // inp. view( len ). We don't adapt levels. 

      void start_scanning( );
        
      symbol read( );
         // Gets the next symbol, and advances the tokenizer.

      void printstate( std::ostream& out ) const; 
         // Print the file reader, and the state that we are in. 

      int read_charinquotes( );  
         // We are aware of all escape sequences, this means that
         // things like \n or \377 or \xFF will be processed correctly.
         // We commit to what we process. 

      bigint read_hexadecimal( ); 
         // Currently not implemented. Maybe it should become a constructor
         // of bigint. 
   };


   inline std::ostream& operator << ( std::ostream& out, tokenizer::state st )
   {
      out << tokenizer::getstring( st ); 
      return out;
   }

   void test( tokenizer& inp ); 
      // Keep on tokenizing until end of file is reached. 
}

#endif


