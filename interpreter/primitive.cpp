
#include "primitive.h"
#include "data/constructors.h"

void interpreter::conv2double( valorref& arg )
{
   if( arg. sel( ) == data::dat_double ) 
      return;

   if( arg. sel( ) == data::dat_u64 )
   {
      arg = valorref( flav_val, data::constr_double( arg. view_u64( )));
      return;
   }
 
   if( arg. sel( ) == data::dat_integer )
   {
      arg = valorref( flav_val, 
               data::constr_double( arg. view_integer( ). approximation( )));
      return;
   }

   throw std::runtime_error( "cannot convert to double" );
}

void interpreter::conv2u64( valorref& arg )
{
   if( arg. sel( ) == data::dat_u64 )
      return;

   if( arg. sel( ) == data::dat_integer )
   {
      arg = valorref( flav_val, data::constr_u64( 
  
   }
}

void interpreter::promote( std::vector< valorref > & args )
{
   for( auto& val : args )
   {
      if( val. sel( ) == data::dat_double )
      {
         for( auto& a : args )
            conv2double(a);
         return;
      }
   }

   for( auto& val : args )
   {
      if( val. sel( ) == data::dat_u64 )
      {
         for( auto& a : args )
            conv2u64(a); 
      }
   }

   // Nothing needs to be done. 
}


void interpreter::primitive::print( std::ostream& out ) const
{
   out << "(primitive)";
}


