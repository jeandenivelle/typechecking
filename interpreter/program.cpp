
#include "program.h"
#include "configuration.h"

void interpreter::term::print( std::ostream& out ) const
{
   switch( sel( ))
   {
   case tm_variable:
      out << "#" << view_variable( ). index( );
      return;

   case tm_constant:
      out << view_constant( ). val( );
      return;

   case tm_fieldof:
      {
         auto f = view_fieldof( );
         out << "( " << f. tm( ) << " ). " << f. name( );
         return;
      }

   case tm_apply:
      {
         auto ap = view_apply( );
         out << ap. name( ) << "(";
         for( size_t i = 0; i != ap. size( ); ++ i )
         {
            if( i != 0 )
               out << ", ";
            else
               out << " ";
            out << ap. arg(i);
         }
         out << " )";
         return;
      }

   }

   std::cout << sel( ) << "\n";
   throw std::logic_error( "print: Don't know how to print this term" );
}


void interpreter::instruction::print( std::ostream& out ) const
{
   switch( sel( ))
   {
   case ins_nop:
      out << "nop";
      return;

   case ins_branch:
      {
         auto br = view_branch( );
         out << "branch( "; 
         out << br. pivot( ) << ", ";
         out << "<def> -> " << br. dflt( ); 
         for( size_t i = 0; i != br. size( ); ++ i )
            out << ", " << br. choice(i) << " -> " << br. target(i); 
         out << " )";
      }
      return;

   case ins_push:
      out << "push " << view_push( ). tm( ); 
      return;

   case ins_goto:
      {
         auto go = view_goto( );
         out << "goto " << go. target( );
         return;
      }
   }
   
   std::cout << sel( ) << "\n";
   throw std::logic_error( "print: Don't know to how print this instruction" );
}


const char* interpreter::getcstring( direction dir )
{
   switch( dir )
   {
   case dir_in:
      return "in";
   case dir_both:
      return "both";
   case dir_out:
      return "out";
   default:
      return "???";
   }
}

void interpreter::block::print( std::ostream& out ) const
{
   out << "Block:\n";
   for( size_t i = 0; i != instr. size( ); ++ i )
      out << "   " << i << " :   " << instr. at(i) << "\n";
}


void interpreter::usercode::print( std::ostream& out ) const
{
   out << "User Code:\n\n";   
   for( const auto& bl : blocks )
      out << '#' << bl. first << ": " << bl. second << "\n";
}


#if 0
// Maybe it will be used in the future:

void interpreter::parameter::print( std::ostream& out ) const
{
   out << dir << " : " << precond;
}
#endif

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

   if( has< usercode > ( ))
      get< usercode > ( ). print( out );

   if( has< primitive > ( ))
   {
      out << "   ";
      get< primitive > ( ). print( out );
   }
}

#if 0
interpreter::program::field_iterator
interpreter::program::resolve( valorref& arg, const identifier& fld ) const
{
   std::cout << "Resolve:\n";
#if 0
#endif
}
#endif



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

