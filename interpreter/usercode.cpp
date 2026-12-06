
#include "usercode.h"

void interpreter::usercode::print( std::ostream& out ) const
{
   out << "User defined function {";
   for( auto p = parnames. begin( ); p != parnames. end( ); ++ p )
   {
      if( p != parnames. begin( ))
         out << ", ";
      else
         out << " ";
      out << *p;
   }
   out << " }:\n\n";
   for( const auto& bl : code )
      out << '#' << bl. first << ": " << bl. second << "\n";
}


