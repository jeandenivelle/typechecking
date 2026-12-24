
#include "ast.h"

void parsing::ast::print( std::ostream& out ) const
{
   switch( sel( ))
   {
   case unit_const:
      out << sel( ) << "( )";
      return;

   case bool_const:
      out << sel( ) << "( " << view_bool_const( ). val( ) << " )";
      return;

   case char_const:
      out << sel( ) << "( " << view_char_const( ). val( ) << " )";
      return;

   case sel_const:
      out << sel( ) << "( " << view_sel_const( ). val( ) << " )";
      return;

   case u64_const:
      out << sel( ) << "( " << view_u64_const( ). val( ) << " )";
      return;

   case integer_const:
      out << sel( ) << "( " << view_integer_const( ). val( ) << " )";
      return;
 
   case double_const:
      out << sel( ) << "( " << view_double_const( ). val( ) << " )";
      return;

   case string_const:
      out << sel( ) << "( " << view_string_const( ). val( ) << " )";
      return;

   case expr_apply:
      {
         auto ap = view_apply( );
         out << ap. name( ) << '(';
         for( size_t i = 0; i != ap. size( ); ++ i ) 
         {
            if( i == 0 )
               out << ' ';
            else
               out << ", ";
            out << ap. arg(i);
         }
         out << " )";
         return;
      }

   case type_selector:
      out << "Selector";
      return;

   case type_ident:
      out << sel( ) << "( " << view_type_ident( ). name( ) << " )";
      return;

   case prop_ident: 
      out << sel( ) << "( " << view_prop_ident( ). name( ) << " )";
      return;

   case prop_selconst:
      out << sel( ) << "( " << view_prop_selconst( ). val( ) << " )";
      return;

   case prop_forall:
      out << sel( ) << "( " << view_prop_unary( ). sub( ) << " )";
      return;

   case prop_and:
   case prop_or:
   case prop_concat:
      {
         out << sel( ) << '(';
         auto nary = view_prop_nary( );

         for( size_t i = 0; i != nary. size( ); ++ i )
         {
            if( i == 0 )
               out << " ";
            else
               out << ", ";
            out << nary. sub(i);
         }
         out << " )";
         return;
      }

   case prop_fieldhas:
      {
         auto has = view_prop_fieldhas( );
         out << sel( ) << "( ." << has. fld( ) << " : " << has. sub( ) << " )";
         return;
      }
   }

   std::cout << "\n\n";
   std::cout << "printing an AST: " << sel( ) << "\n";
   throw std::logic_error( "dont know how to print" );
}



void parsing::ast::print( std::ostream& out, const indentation ind ) const
{

}

