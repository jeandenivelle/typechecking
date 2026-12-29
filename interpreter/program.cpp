
#include "program.h"

void interpreter::function::print( std::ostream& out ) const
{
   out << "(";
   for( auto p = precond. begin( ); p != precond. end( ); ++ p )
   {
      if( p != precond. begin( ))
         out << ", ";
      else 
         out << " ";
      out << *p;
   }
   out << " ) -> " << resflav << " : " << resprop << "\n";

#if 0
   if( has< usercode > ( ))
      get< usercode > ( ). print( out );
#endif

   if( has< primitive > ( ))
   {
      out << "   ";
      get< primitive > ( ). print( out );
   }
}


void interpreter::program::print( std::ostream& out ) const
{
   out << "Program:\n\n";

   if( fields. size( ))
   {
      out << "Fields:\n";
      for( const auto& fld : fields )
         out << "   " << fld. first << " : " << fld. second << "\n";

      out << "\n";
   }

   out << "Functions:\n";
   for( const auto& func: functions )
   {
      out << "   "  << func. first << ":\n";
      out << func. second;
   }
   out << "\n"; 
}

