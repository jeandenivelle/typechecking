
#include "program.h"
#include "configuration.h"

void interpreter::term::print( std::ostream& out ) const
{
   switch( sel( ))
   {
   case tm_variable:
      out << "$" << view_variable( ). var( );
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

   case ins_init:
      {
         auto init = view_init( );
         out << "init " << init. var( ) << " = " << init. tm( ); 
         return; 
      }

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
   for( auto p = pars. begin( ); p != pars. end( ); ++ p )
   {
      if( p != pars. begin( ))
         out << ", ";
      else
         out << " ";
      out << *p;
   }
   out << " ) -> " << resflav << " : " << resprop; 

   
}

#if 0
interpreter::program::field_iterator
interpreter::program::resolve( valorref& arg, const identifier& fld ) const
{
   std::cout << "Resolve:\n";
#if 0
   std::cout << "   " << arg << "\n";
   for( auto p = f1; p != f2; ++ p )
      std::cout << ( p -> first ) << " : " << ( p -> second ) << "\n";

   // We first determine the viable candidates, then
   // we select the best.

   std::vector< field_iterator > candidates;
   for( auto p = f1; p != f2; ++ p )
   {
      auto q = run_automaton( p -> second. precond. automaton, arg );
      std::cout << "state = " << q << "\n";
      if( automata. at( p -> second. precond. automaton ). accept. at(q).
          contains( p -> second. precond. label ))
      {
         candidates. push_back(p);
      }

      if( candidates. size( ) == 1 )
         return candidates. front( );
      else
         return f2; 
   }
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
      out << "   "  << func. first << "\n";
      out << func. second;  
   }
   out << "\n"; 
}

