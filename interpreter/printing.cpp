
#include "flatterm.h"
#include "instruction.h"

void interpreter::flatterm::print( std::ostream& out ) const
{
   switch( sel( ))
   {
#if 0
   case flat_debruijn:
      out << '#' << view_debruijn( ). index( );
      return;

   case flat_extr_debruijn:
      out << "extr #" << view_debruijn( ). index( );
      return;
#endif

#if 0
   case tm_constant:
      out << view_constant( ). val( );
      return;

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
#endif
   }

   std::cout << sel( ) << "\n";
   throw std::logic_error( "print: Don't know how to print this flatterm" );
}


void interpreter::instruction::print( std::ostream& out ) const
{
   switch( sel( ))
   {
   case ins_nop:
      out << "nop";
      return;

   case ins_comment:
      out << "   // " << view_comment( ). blah( );
      return;

   case ins_create:
      out << "createvar";
      return;

   case ins_ref:
      out << "ref #" << view_debruijn( ). ind( );
      return;

   case ins_copy: 
      out << "copy #" << view_debruijn( ). ind( );
      return;

   case ins_extr:
      out << "extr #" << view_debruijn( ). ind( );
      return;

   case ins_cref_scalfield:
      {
         auto scal = view_scalfield( );
         out << "scalfield #" << scal. ind( ) << " <- ." << scal. name( );
         return;
      }

   case ins_init:
      {
         auto init = view_init( );
         out << "init #" << init. ind( ) << " <- " << init. val( );
         return;
      }

   case ins_call:
      {
         auto call = view_call( );
         out << '#' << call. ind( ) << " <- call " << call. name( );
         out << '/' << call. arity( );
         return;
      }

#if 0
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

   case ins_goto:
      {
         auto go = view_goto( );
         out << "goto " << go. target( );
         return;
      }
#endif
   }

   std::cout << sel( ) << "\n";
   throw std::logic_error( "print: Don't know to how print this instruction" );
}

#if 0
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


#if 0
interpreter::program::field_iterator
interpreter::program::resolve( valorref& arg, const identifier& fld ) const
{
   std::cout << "Resolve:\n";
}
#endif



#endif

