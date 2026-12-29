
#include "constructors.h"

data::tree data::constr_unit( )
{
   return tree( dat_unit, std::nullopt );
}

data::tree data::constr_bool( bool b )
{
   return tree( dat_bool, std::nullopt, b );
}

data::tree data::constr_char( char c )
{
   return tree( dat_char, std::nullopt, c );
}

data::tree data::constr_sel( const char* c )
{
   return tree( dat_sel, std::nullopt, ::usel(c));
}

data::tree data::constr_u64( size_t i )
{
   return tree( dat_u64, std::nullopt, (size_t) i );
}

data::tree data::constr_double( double d )
{
   return tree( dat_double, std::nullopt, d );
}

data::tree data::constr_integer( const bigint& i )
{
   return tree( dat_integer, std::nullopt, i );
}

data::tree data::constr_string( std::string_view str )
{
   data::tree res = tree( dat_array, std::nullopt, { } );
   for( char c : str )
      res. view_array( ). push_back( data::tree( dat_char, std::nullopt, c ));   

   return res; 
}

data::tree data::constr_tuple( const std::vector< tree > & sub )
{
   tree res = tree( dat_tuple, std::nullopt, { } );
   for( const auto& s : sub )
      res. view_tuple( ). push_back(s);

   return res;
}

data::tree data::constr_array( const std::vector< tree > & sub )
{
   tree res = tree( dat_array, std::nullopt, { } );
   for( const auto& s : sub )
      res. view_array( ). push_back(s);

   return res;
}

