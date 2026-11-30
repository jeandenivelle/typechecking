
#include "configuration.h"


interpreter::valorref
interpreter::configuration::eval( const term& tm ) 
{
   switch( tm. sel( ))
   {

   case tm_variable:
      {
         auto p = variables. find( tm. view_variable( ). var( ));
         if( p == variables. end( ))
         {
            std::cout << "variable: " << tm. view_variable( ). var( ) << "\n";
            throw std::logic_error( "did not find variable" );
         }
 
         return p -> second. makereference( );
      }

   case tm_fieldof:
      {
         auto fld = tm. view_fieldof( );
         valorref sub = eval( fld. tm( )); 
         auto f = prog -> fields. equal_range( fld. name( )); 
         auto picked = prog -> resolve( sub, f. first, f. second );
         if( picked == f. second )
            throw std::logic_error( "could not pick" ); 
         std::cout << picked -> second << "\n";
         size_t index = ( picked -> second ). index;

         if( sub. flav == flav_ref || sub. flav == flav_constref )
            return valorref( flav_constref, & sub. thepointer( ) -> view_tuple( ). val( index ));
         else
            throw std::logic_error( "dontknow" );
      }

   }

   std::cout << "did not know how to evaluate: " << tm << "\n\n";
   std::abort( );
}


void interpreter::configuration::print( std::ostream& out ) const
{
   out << "in function " << ( func -> first );
   out << "[ #" << ( blk -> first ) << ", " << index << " ]\n";
   for( const auto& v : variables )
      out << "   " << v. first << " : " << v. second << "\n";
}

