
#ifndef DATA_CONSTRUCTORS_
#define DATA_CONSTRUCTORS_

#include <string_view>

#include "tree.h"

namespace data
{
   tree constr_bool( bool b );
   tree constr_sel( const char* c );
   tree constr_u64( size_t ind );

   tree constr_tuple( const std::vector< tree > & sub );
   tree constr_array( const std::vector< tree > & sub );

   tree constr_string( std::string_view v );
      // A string is just an array of characters.
}

#endif

