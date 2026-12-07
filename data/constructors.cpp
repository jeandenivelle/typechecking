
#include "constructors.h"

data::tree data::constr_bool( bool b )
{
   return tree( dat_bool, b );
}

data::tree data::constr_char( char c )
{
   return tree( dat_char, c );
}

data::tree data::constr_sel( const char* c )
{
   return tree( dat_sel, ::usel(c));
}

data::tree data::constr_u64( size_t i )
{
   return tree( dat_u64, (size_t) i );
}

data::tree data::constr_double( double d )
{
   return tree( dat_double, d );
}

data::tree data::constr_integer( const bigint& i )
{
   return tree( dat_integer, i );
}

data::tree data::constr_string( std::string_view str )
{
   data::tree res = tree( dat_array, { } );
   for( char c : str )
      res. view_array( ). push_back( data::tree( dat_char, c ));   

   return res; 
}

data::tree data::constr_tuple( const std::vector< tree > & sub )
{
   tree res = tree( dat_tuple, { } );
   for( const auto& s : sub )
      res. view_tuple( ). push_back(s);

   return res;
}

data::tree data::constr_array( const std::vector< tree > & sub )
{
   tree res = tree( dat_array, { } );
   for( const auto& s : sub )
      res. view_array( ). push_back(s);

   return res;
}

