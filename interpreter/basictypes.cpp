
#include "basictypes.h"

const char* interpreter::getcstring( flavour flav )
{
   if( flav == flav_val )
      return "val"; 
   if( flav == flav_constval )
      return "constval";

   if( flav == flav_ref )
      return "ref";
   if( flav == flav_constref )
      return "constref";

   return "???";
}


interpreter::valorref
interpreter::valorref::makereference( ) 
{
   switch( flav )
   {
   case flav_val:
      return valorref( flav_ref, & val. value( ));

   }
   std::cout << "getreference: " << flav << "\n\n"; 

}


const data::tree* 
interpreter::valorref::aspointer( ) const
{
   switch( flav )
   {
   case flav_constval:
      return & val. value( ); 
   case flav_constref:
      return pntr;
   }
   std::cout << "aspointer: " << flav << "\n\n";
   throw std::logic_error( "non-const access to const value requested" );
}


data::tree*
interpreter::valorref::aspointer( ) 
{
   switch( flav )
   {
   case flav_val:
   case flav_constval:
      return & val. value( );
   case flav_ref:
   case flav_constref:
      return const_cast< data::tree* > ( pntr );
   }
   throw std::logic_error( "reached the unreachable" );
}


void
interpreter::valorref::print( std::ostream& out ) const
{
   switch( flav )
   {
   case flav_val:
      out << "value( " << val. value( ) << " )";
      return;

   case flav_constref:
      out << "constreference( " << *pntr << " )";
      return;
 
   case flav_ref:
      out << "reference( " << *pntr << " )";
      return;
   }

   std::cout << "printing a valorref: " << flav << "\n";
   throw std::logic_error( "don't know how to print this flavour" );
}


