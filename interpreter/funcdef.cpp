
#include "funcdef.h"

void interpreter::funcdef::print( std::ostream& out ) const
{
   out << "Function:\n";
   for( const auto& par : parameters )
   {
      out << "   " << par. first << " : " << par. second << "\n";
   }
   out << "\n";

   out << "Body:\n";
   for( const auto& bl : body )
      out << '#' << bl. first << ": " << bl. second << "\n";
}


