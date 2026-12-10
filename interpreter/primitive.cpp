
#include "primitive.h"
#include "data/constructors.h"


void interpreter::conv2u64( valorref& arg )
{
   switch( arg. sel( ))
   {
   case data::dat_u64:
      return;

   case data::dat_integer:
      arg = valorref( flav_val, 
               data::constr_u64( 
                  arg. view_integer( ). convert< std::uint64_t > ( )) ); 
      return;

   case data::dat_double:
      arg = valorref( flav_val, data::constr_u64( arg. view_double( )) );
      return;
   }

   throw std::runtime_error( "cannot convert to u64" );
}


void interpreter::conv2integer( valorref& arg )
{
   switch( arg. sel( )) 
   {
   case data::dat_u64:
      arg = valorref( flav_val, data::constr_integer( arg. view_u64( )) );
      return;

   case data::dat_integer:
      return;

   case data::dat_double:
      arg = valorref( flav_val, 
                      data::constr_integer( (int64_t) arg. view_double( )) );
      return;
   }

   throw std::runtime_error( "cannot convert to integer" );
}


void interpreter::conv2double( valorref& arg )
{
   switch( arg. sel( ))
   {
   case data::dat_u64:
      arg = valorref( flav_val, data::constr_double( arg. view_u64( )));
      return;
 
   case data::dat_integer:
      arg = valorref( flav_val, 
               data::constr_double( arg. view_integer( ). approximation( )));
      return;

   case data::dat_double:
      return;
   }

   throw std::runtime_error( "cannot convert to double" );
}


bool interpreter::wider( data::selector sel1, data::selector sel2 )
{
   if( sel1 == data::dat_u64 )
      return false;

   if( sel1 == data::dat_integer )
      return sel2 == data::dat_u64; 
  
   if( sel1 == data::dat_double )
      return sel2 == data::dat_u64 || sel2 == data::dat_integer;

   return false;
}


void interpreter::promote( std::vector< valorref > & args )
{
   if( args. size( ) < 2 )  
      return;

   auto commontype = args[0]. sel( );
   for( size_t i = 1; i != args. size( ); ++ i )
   {
      if( wider( args[i]. sel( ), commontype ))
         commontype = args[i]. sel( );
   }

   switch( commontype )
   {
   case data::dat_u64:
      for( auto& a : args )
         conv2u64(a);
      return;

   case data::dat_integer:
      for( auto& a : args )
         conv2integer(a);
      return;

   case data::dat_double:
      for( auto& a : args )
         conv2double(a);
      return;
   }
}


int interpreter::compare( std::vector< valorref > args )
{
   promote( args ); 
   

}


interpreter::valorref
interpreter::prim_add( std::vector< valorref > args, size_t dontcare )
{
   std::cout << "adding\n";
}


interpreter::valorref 
interpreter::prim_size( std::vector< valorref > args, size_t ind )
{
   if( args. size( ) != 1 ) 
      throw std::logic_error( "size: need exactly one argument" );
   const auto* p = args. front( ). aspointer( );
   if( p -> sel( ) != data::dat_tuple )
      throw std::logic_error( "size: object not tuple" );
   p = &p -> view_tuple( ). val( ind );
   if( p -> sel( ) != data::dat_array )
      throw std::logic_error( "still cannot take size" );
   return valorref( flav_val, data::constr_u64( p -> view_array( ). size( ))); 
}


void interpreter::primitive::print( std::ostream& out ) const
{
   out << "primitive #" << index;
}


