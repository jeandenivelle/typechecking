
#include "tokenizer.h"

namespace
{
   // Will probably not be used any more:

   bool starts_ident( char c )
   {
      return isalpha(c) || c == '_'; 
   }

   bool continues_ident( char c )
   {
      return isalpha(c) || isdigit(c) || c == '_' ;
   }

   // This is used:

   bool ishexdigit( char c )
   {
      return isdigit(c) || 
             ( c >= 'a' && c <= 'f' ) ||
             ( c >= 'A' && c <= 'F' ); 
   }

   int transhexdigit( char c ) 
   {
      if( isdigit(c)) return c - '0';
      if( c >= 'a' && c <= 'f' ) return c - 'a' + 10;
      return c - 'A' + 10;
   }

   bool isindentation( char c )
   {
      return c == ' ' || c == '\t';
   }
}

const char* parsing::tokenizer::getstring( state st )
{
   switch( st )
   {
      case state_scanning: return "scanning";
      case state_start: return "start";
      case state_out: return "out";
      case state_eof: return "eof";
      case state_error: return "error";
   }
   return "???";
}


lexing::classifier< char, parsing::symbolval > 
parsing::tokenizer::build_classifier( )
{
   using namespace lexing;

   classifier< char, symbolval > cls( sym_SCANERROR );

   cls.insert( just( '(' ), sym_LPAR );
   cls.insert( just( ')' ), sym_RPAR );
   cls.insert( just( '{' ), sym_LBRACE );
   cls.insert( just( '}' ), sym_RBRACE );
   cls.insert( just( '[' ), sym_LBRACKET );
   cls.insert( just( ']' ), sym_RBRACKET );

   cls.insert( just( ':' ), sym_COLON );
   cls.insert( just( ';' ), sym_SEMICOLON );
   cls.insert( just( ',' ), sym_COMMA );
   cls.insert( just( '.' ), sym_DOT );

   cls.insert( word( ":=" ), sym_DEF );
   cls.insert( word( "=>" ), sym_ARROW );
   cls.insert( just( '=' ), sym_ASSIGN );
   cls.insert( word( "::" ), sym_SEPARATOR );
   cls.insert( word( "@" ), sym_WITH );
  
   cls.insert( ( just( ' ' ) | just( '\t' )). plus( ), sym_WHITESPACE );

   // Identifiers and the likes of it:

   auto varfirst = range( 'a', 'z' ) | range( 'A', 'Z' );
   auto varnext = range( 'a', 'z' ) | range( 'A', 'Z' ) |
	              just( '_' ) | range( '0', '9' );

   cls. insert( varfirst * varnext.star( ), sym_VARIABLE );

   cls. insert( word( "prefix" ), sym_PREFIX );
  
   cls. insert( word( "clique" ), sym_CLIQUE );
   cls. insert( word( "constant" ), sym_CONSTANT );
   cls. insert( word( "struct" ), sym_STRUCT );
   cls. insert( word( "function" ), sym_FUNCTION );
   cls. insert( word( "constructor" ), sym_CONSTRUCTOR );
   cls. insert( word( "property" ), sym_PROPERTY );
   cls. insert( word( "end" ), sym_END );

   cls. insert( word( "while" ), sym_WHILE );
   cls. insert( word( "for" ), sym_FOR );
   cls. insert( word( "if" ), sym_IF );
   cls. insert( word( "else" ), sym_ELSE );
   cls. insert( word( "switch" ), sym_SWITCH );
   cls. insert( word( "scope" ), sym_SCOPE );
   cls. insert( word( "exit" ), sym_EXIT );
   cls. insert( word( "restart" ), sym_RESTART );
   cls. insert( word( "exit" ), sym_EXIT );
   cls. insert( word( "return" ), sym_RETURN );

   cls. insert( word( "Selector" ), sym_SELECTOR );

   cls. insert( word( "in" ), sym_EL );

   cls. insert( word( "true" ), sym_BOOLCONST );
   cls. insert( word( "false" ), sym_BOOLCONST );
   cls. insert( word( "trivial" ), sym_UNITCONST );

   auto digits = range( '0', '9' ). plus( );
   auto hexdigit = range( '0', '9' ) | range( 'a', 'f' ) | range( 'A', 'F' );
   auto hexdigits = hexdigit. plus( );

      // We allow redundant leading zeros in integer constants, 
      // because we will use a different syntax for hexadecimal,
      // namely 0X{hexdigit}*. (Note that the syntax below is
      // not in agreement with this comment.) 

   auto exp = ( just( 'e' ) | just( 'E' )) *
                   ( just( '-' ) | just( '+' )). optional( ) *
                   range( '0', '9' ). plus( );

   auto optminus = just( '-' ). optional( );
  
   cls. insert( optminus * digits * exp, sym_DOUBLECONST );
 
   cls. insert( optminus * 
                digits * just( '.' ) * digits. optional( ) * exp. optional( ), 
                sym_DOUBLECONST );
                 
   cls. insert( digits. optional( ) * just( '.' ) * digits * exp. optional( ), 
                sym_DOUBLECONST );
   
   cls. insert( optminus * digits, sym_INTEGERCONST );
   cls. insert( optminus * just( '0' ) * ( just( 'x' ) | just( 'X' )) * 
                hexdigits, sym_INTEGERCONST );

      // If the integer is >= 0 and not too big, it could be an U64.
      // We decide this later when we compute the attribute. 

   cls. insert( just( '?' ) * varfirst * varnext. star( ), sym_SELECTORCONST );

   // Static string and character constants:

   auto escape = word( "\\n" ) | word( "\\t" ) | 
                 word( "\\v" ) | word( "\\r" ) | 
                 word( "\\f" ) | word( "\\\'" ) | 
                 word( "\\\"" ) | word( "\\\\" ) | 
                 ( just( '\\' ) * range( '0', '3' ). optional( ) * 
                                  range( '0', '7' ). optional( ) * 
                                  range( '0', '7' )) | 
                 ( word( "\\x" ) * hexdigit * hexdigit );

   auto onechar = range( 'a', 'z' ) | range( 'A', 'Z' ) | range( '0', '9' );

   constexpr char allowedinstring[] = "`,.+-*/#$%:;=_!?|&()[]{}<>^@~ \t";

   for( char c : allowedinstring )
      onechar |= just(c);

   cls. insert( just( '\'' ) *
                ( onechar | escape | just( '"' )) *
                  just( '\'' ),
                sym_CHARCONST );

   cls. insert( just( '"' ) *
                ( onechar | escape | just( '\'' ) ). star( ) *
                just( '"' ), sym_STRINGCONST );

   // We use Python names as much as possible:

   cls.insert( word( "+=" ), sym_IADD );
   cls.insert( word( "-=" ), sym_ISUB );
   cls.insert( word( "*=" ), sym_IMUL );
   cls.insert( word( "/=" ), sym_ITRUEDIV );
   cls.insert( word( "%=" ), sym_IMOD );
   cls.insert( word( "^=" ), sym_IPOW );

   cls. insert( word( "<<" ), sym_READ );
   cls. insert( word( ">>" ), sym_WRITE );

   cls. insert( just( '|' ), sym_OR );
   cls. insert( just( '&' ), sym_AND );
   cls. insert( just( '!' ), sym_NOT );
   cls. insert( just( '#' ), sym_LEN );

   cls.insert( word( "==" ), sym_EQ );
   cls.insert( word( "!=" ), sym_NE );
   cls.insert( word( "<" ), sym_LT );
   cls.insert( word( ">" ), sym_GT );
   cls.insert( word( "<=" ), sym_LE );
   cls.insert( word( ">=" ), sym_GE );
   cls.insert( word( "<=>" ), sym_CMP );

   cls.insert( just( '+' ), sym_ADD );
   cls.insert( just( '-' ), sym_SUB );
   cls.insert( just( '*' ), sym_MUL );
   cls.insert( just( '/' ), sym_TRUEDIV );
   cls.insert( just( '%' ), sym_MOD );
   cls.insert( just( '^' ), sym_POW );

   cls. insert( word( "++" ), sym_PLUSPLUS );
   cls. insert( word( "--" ), sym_MINUSMINUS );

   return minimize( make_deterministic( cls ));
}




std::pair< parsing::symbolval, size_t >
parsing::tokenizer::read_indentation( )
{
   size_t i = 0; 
   while( inp.has(i+1) && isindentation( inp.peek(i)) )
      ++ i; 
   return std::pair( sym_WHITESPACE, i );
}


std::pair< parsing::symbolval, size_t >
parsing::tokenizer::try_flat_comment( )
{
   constexpr char start[] = "//";

   uint64_t length = 0;
   while( start[ length ] && 
          inp. has( length + 1 ) && start[ length ] == inp. peek( length ))
   {
      ++ length;
   }

   if( !start[ length ] )
   {
      inp. commit( length );

      while( inp. has(1) && inp. peek(0) != '\n' )
      {
         inp. commit(1);
         length += 1;
      }

      if( !inp. has(1))
         return { sym_EOFINCOMMENT, length }; 

      inp. commit(1); 
      length += 1;
      return { sym_COMMENT, length };
   }
   return { sym_EMPTY, 0 };
}


std::pair< parsing::symbolval, size_t > 
parsing::tokenizer::try_nested_comment( )
{
   // So that it won't read the second character when the first one 
   // is not < :

   if( inp.has(1) && inp.peek(0) == '<' &&
       inp.has(2) && inp.peek(1) == '#' )
   {
      inp. commit(2);
      uint64_t length = 2;
      uint64_t depth = 1;
   restart:
      if( depth == 0 )
         return { sym_COMMENT, length };

      if( inp.has(2))
      {
         if( inp.peek(0) == '<' && inp. peek(1) == '#' )
         {
            inp. commit(2);
            length += 2;
            depth += 1;
            goto restart;
         }

         if( inp. peek(0) == '#' && inp. peek(1) == '>' )
         {
            inp. commit(2);
            length += 2;
            depth -= 1;
            goto restart;
         } 
      }

      if( inp. has(1))
      {
         length += 1;
         inp. commit(1);
         goto restart;
      } 
      else
         return { sym_EOFINCOMMENT, length };
   }
   return { sym_EMPTY, 0 };
}


std::pair< parsing::symbolval, size_t >
parsing::tokenizer::try_comment( )
{
   auto p = try_flat_comment( );
   if( p. second )
      return p;

   p = try_nested_comment( );
   if( p. second )
      return p;

   return { sym_EMPTY, 0 };
}

void parsing::tokenizer::commit_indentation( size_t len )
{
   while( len < indentation. size( ))
      indentation. pop_back( );

   size_t i = indentation. size( );
   while( i < len ) 
   {
      indentation. push_back( inp. peek(i) );
      ++ i;
   }

   inp. commit( len );
}


void 
parsing::tokenizer::start_scanning( )
{
   currentstate = { state_scanning, 0 };
   parentheses = 0;
   remaining = 0;
}

parsing::symbol 
parsing::tokenizer::read( )
{
   static auto cls = build_classifier( );

restart:
   auto start = fileposition( inp. line, inp. column );
   std::pair< symbolval, size_t > p; 

   switch ( currentstate. first )
   {
   case state_start:
      for( auto c : indentation )
      {
         if( c == '\t' ) std::cout << "T";
         if( c == ' ' ) std::cout << "S";
      }

      std::cout << " [";
      for( auto p = levels. begin( ); p != levels. end( ); ++ p )
      {
         if( p == levels. begin( ))
            std::cout << " ";
         else
            std::cout << ", ";
         std::cout << *p;
      }
      std::cout << " ]\n";

      p = read_indentation( );   
         // Length can be 0.

      if( !inp. has( p. second + 1 ))
      {
         if( inp. eof( ))
            currentstate. first = state_eof;
         else
            currentstate. first = state_error; 
         
         currentstate. second = levels. size( ); 
         goto restart; 
      }
 
      if( inp. peek( p. second ) == '\n' )
      {
         inp. commit( p. second + 1 ); 
         goto restart;
      }

      {
         auto comm = try_comment( );
         if( comm. second )
         {
            if( comm. first != sym_COMMENT ) 
            {
               return symbol( p. first, location( inp. filename, start,
                                     { inp.line, inp.column } ));
            }
            goto restart;
         }
      }

      // the input buffer:  

      {
         // Find first difference or end:
 
         size_t i = 0;
         while( i < indentation. size( ) && i < p. second && 
                indentation[i] == inp. peek(i))
         {
            ++ i;
         }

         if( i == indentation. size( ))
         {
            if( i == p. second )
            {
               // No change in indentation:

               inp. commit( p. second ); 
               start_scanning( ); 
               goto restart; 
            }
            else
            {
               // Indentation extends: 

               levels. push_back( indentation. size( ));
               for( size_t i = indentation. size( ); i != p. second; ++ i )
                  indentation. push_back( inp. peek(i));
              
               start_scanning( ); 
               inp. commit( p. second );
               return symbol( sym_INDENT, location( inp. filename, start,
                                          { inp.line, inp.column } ));  
            }
         }

         // We will reduce indentation:

         size_t nr = 0;
         while( levels. size( ) && i < levels. back( ))
         {
            ++ nr;
            levels. pop_back( );
         }
 
         if( levels. size( ) && 
             i == levels. back( ) && i == p. second )
         {
            // Normal situation, returning to an earlier level.

            indentation. resize(i);
            levels. pop_back( );
            ++ nr;
  
            currentstate = { state_out, nr };
            inp. commit( p. second );
            goto restart;
         }  

         if( levels. size( ) == 0 )
            throw std::logic_error( "it cannot happen" );

         symbolval err = ( i == p. second ) ? 
                 sym_UNKNOWNLEVEL : sym_TABSPACECONFL;

         indentation. clear( );
         for( size_t i = 0; i != p. second; ++ i )
            indentation. push_back( inp. peek(i));

         inp. commit( p. second );
         ++ nr;
         currentstate = { state_out, nr };
          
         return symbol( err, location( inp. filename, start,
                           { inp. line, inp. column } ));
      }

   case state_out:
   case state_eof:
      if( currentstate. second != 0 )
      {
         -- currentstate. second;
	 return symbol( sym_OUTDENT, 
                   location( inp. filename, start, { inp.line, inp.column } ));
      }

      if( currentstate. first == state_out )
      {
         start_scanning( ); 
         goto restart;
      }

      return symbol( sym_EOF,
                     location( inp. filename, start, 
                                { inp.line, inp.column } ));

   case state_scanning:
      {
      whitespace:
         if( !inp. has(1)) 
            throw std::runtime_error( "end-of-file" );

         if( isspace( inp. peek(0)) && inp. peek(0) != '\n' )
         { 
            inp. commit(1);
            goto whitespace;
         }
 
         if( inp. peek(0) == '\n' )
         {
            while( inp. has(1) && inp. peek(0) == '\n' )
               inp. commit(1); 

            if( parentheses || remaining )
               goto whitespace;
 
            currentstate = { state_start, 0 };

            // inp.line has advanced by one since start:

            return symbol( sym_NL, location( inp. filename, start, 
                                             { inp. line, 0 } ));
         } 

         {
            auto comm = try_comment( );
            if( comm. second )
            {
               if( comm. first == sym_COMMENT )
               {
                  currentstate = { state_start, 0 };
                  return symbol( sym_NL, location( inp. filename, start,
                                             { inp.line, inp.column } ));
               }
               else
               {
                  return symbol( comm. first, location(  inp. filename, start, 
                                             { inp. line, inp. column } ));
               }
            }
         }
 
         p = lexing::readandclassify( cls, inp );

         if( p. second == 0 )
         {
            // We know that inp. has(1), so we can safely commit to 1.
 
            std::string attr; 
            attr. push_back( inp. peek(0)); 
            inp. commit(1);
            return symbol( sym_SCANERROR, 
                           location( inp. filename, start,
                                     { inp. line, inp. column } ), attr );
         }

         location loc( inp. filename, start, 
                       { inp. line, inp. column + p. second } );

         if( p. first == sym_WHITESPACE )
         {
            inp. commit( p. second );
            goto restart;
         }

         switch( p. first )
         {
         case sym_VARIABLE:
            {
               auto attr = std::string( inp. view( p. second )); 
               inp. commit( p. second );
               return symbol( sym_VARIABLE, loc, std::move( attr ));
            }

         case sym_UNITCONST:
            {
               inp. commit( p. second );
               return symbol( sym_UNITCONST, loc );  
            } 

         case sym_BOOLCONST:
            {
               if( inp. view( p. second ) == "false" )
               {
                  inp. commit( p. second );
                  return symbol( sym_BOOLCONST, loc, false );
               }

               if( inp. view( p. second ) == "true" ) 
               {
                  inp. commit( p. second );
                  return symbol( sym_BOOLCONST, loc, true );
               }
 
               throw std::runtime_error( "unreachable" );
            }

         case sym_CHARCONST:
            {
               inp. commit(1);   // Opening '
               char c = read_charinquotes( );
               inp. commit(1);   // Closing ' 

               return symbol( sym_CHARCONST, loc, c ); 
            } 

         case sym_INTEGERCONST:
            {
               auto vw = inp. view( p. second );
               uint16_t base = 10;

               if( p. second >= 2 && vw[0] == '0' && 
                   ( vw[1] == 'x' || vw[1] == 'X' ))
               {
                  base = 16;
                  vw. remove_prefix(2);
               }

               auto res = bigint( vw, base );
               inp. commit( p. second );

               if( res. fits_into< uint64_t > ( ))
                  return symbol( sym_U64CONST, loc, res. convert<uint64_t> ());
               else  
                  return symbol( sym_INTEGERCONST, loc, std::move( res )); 
            } 
    
         case sym_DOUBLECONST:
            {
               auto attr = std::string( inp. view( p. second )); 

               try
               {
                  double d = std::stod( std::string( inp. view( p. second )));
                  inp. commit( p. second );
                  return symbol( sym_DOUBLECONST, loc, d );
               }
               catch( const std::out_of_range& )
               {
                  inp. commit( p. second ); 
                  return symbol( sym_SCANERROR, loc, attr ); 
               } 
            }

         case sym_SELECTORCONST:
            { 
               auto attr = std::string( inp. view( p. second ));
               inp. commit( p. second );

               return symbol( sym_SELECTORCONST, loc, usel( attr ));
            }  

         case sym_STRINGCONST:
            {
               std::string res; 
               std::cout << "string: " << inp. view( p. second ) << "\n";

               inp. commit(1);      // The opening "

               while( inp. peek(0) != '\"' )
                  res. push_back( read_charinquotes());
 
               inp. commit(1);     // The closing "
 
               return symbol( sym_STRINGCONST, loc, res ); 
            }
         }
 
         // This solves a problem that the 2021 version had:

         if( p. first == sym_OR || p. first == sym_AND )
            remaining = 1;
         else
            remaining = 0;

         if( p. first == sym_LPAR || p. first == sym_LBRACKET || p. first == sym_LBRACE )
         {
            ++ parentheses;
         }

         if( p. first == sym_RPAR || p. first == sym_RBRACKET || p. first == sym_RBRACE )
         {
            if( parentheses > 0 )
               -- parentheses;
         }

         inp. commit( p. second );
         return symbol( p. first, loc );
      }

   case state_error:
      return symbol( sym_FILEERROR, 
                      location( start, fileposition( inp.line, inp.column ) ) );
   }
   printstate( std::cout ); 
   throw std::runtime_error( "state not implemented" ); 
}


void parsing::tokenizer::printstate( std::ostream& out ) const
{
   out << "tokenizer " << inp;
   out << "state = " << currentstate. first;
   out << "(" << currentstate. second << ")\n";
}


int parsing::tokenizer::read_charinquotes( ) 
{
   char c = inp. peek(0); 
   if( c != '\\' )
   {
      inp. commit(1);
      return c;
   }

   inp. commit(1);
   c = inp. peek(0);
   if( c == 'x' )
   {
      inp. commit(1); c = inp. peek(0);

      int res = 0;
      while( ishexdigit(c))
      {
         res <<= 4;
         res += transhexdigit(c);
         inp. commit(1); c = inp. peek(0);
      }
      return res; 
   }

   if( isdigit(c))
   {
      int res = 0;

      while( true ) 
      {
         if( c < '0' || c > '7' ) return res; 
            // Not an octal digit.

         int res1 = ( res << 3 ) + ( c - '0' ); 
         if( res1 >= 256 ) return res;
            // This happens when there are 3 digits, and the first >= 4.

         res = res1; 
         inp. commit(1); 
         c = inp. peek(0); 
      } 
   }

   inp. commit(1);
   switch(c)
   {
   case 'n': return '\n';
   case 't': return '\t';
   case 'v': return '\v';
   case 'r': return '\r';
   case 'f': return '\f'; 
   }
   return c; 
}

void parsing::test( tokenizer& inp )
{
   symbol sym = inp. read( );
   std::cout << "--> " << sym << "\n";
   while ( sym.val != sym_EOF && sym.val != sym_SCANERROR &&
           sym.val != sym_FILEERROR )
   {
      sym = inp. read( );
      std::cout << "--> " << sym << "\n";
   }
   std::cout << "that's a terminating symbol\n";
}


