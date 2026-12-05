
#include "funcdef.h"


void
interpreter::declaration::print( std::ostream& out ) const
{
   out << flav << " : " << precond; 
}

void interpreter::primitive::print( std::ostream& out ) const
{
   out << "(primitive)";
}

void 
interpreter::usercode::addparameter( const std::string& name, 
                                     flavour flav, const property& prop )
{
   parameters. push_back( declaration( flav, prop ));
   parnames. push_back( name );
}

void interpreter::usercode::print( std::ostream& out ) const
{
   out << "User defined function:\n";
   if( parameters. size( ))
   {
      out << "Parameters\n";
      for( size_t i = 0; i != parameters. size( ); ++ i )
         out << "   " << parameters[i] << "  -> " << parnames[i] << "\n";
      out << "\n";
   }

   out << "Code:\n";
   for( const auto& bl : code )
      out << '#' << bl. first << ": " << bl. second << "\n";
}


