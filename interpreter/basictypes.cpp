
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
interpreter::valorref::thepointer( ) const
{
   switch( flav )
   {
   case flav_ref:
   case flav_constref:
      return pntr;
   }
   std::cout << "aspointer: " << flav << "\n\n";
   throw std::logic_error( "boom" );
}


data::tree*
interpreter::valorref::thepointer( ) 
{
   switch( flav )
   {
   case flav_ref:
   case flav_constref:
      return const_cast< data::tree* > ( pntr );
   }
   std::cout << "aspointer: " << flav << "\n\n";
   throw std::logic_error( "boom" );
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


void 
interpreter::declaration::print( std::ostream& out ) const
{ 
   out << flav; 
   if( isfixed ) 
      out << " (fixed), ";
   else
      out << ", ";
   out << precond; 
}


