
#include "program.h"
#include "configuration.h"

// Here are the print functions of small classes.
// I did not want to create a separate print file:

void interpreter::term::print( std::ostream& out ) const
{
   switch( sel( ))
   {
   case tm_variable:
      out << "$" << view_variable( ). var( );
      return;
      
   case tm_fieldof:
      {
         auto f = view_fieldof( );
         out << "( " << f. tm( ) << " ). " << f. name( );
         return;
      }
   }

   std::cout << sel( ) << "\n";
   throw std::logic_error( "print: Don't know to print this term" ); 
}


void interpreter::instruction::print( std::ostream& out ) const
{
   switch( sel( ))
   {
   case ins_nop:
      out << "nop";
      return;

   case ins_branch_sel:
      {
         auto br = view_branch_sel( );
         out << "branch< selector > ( "; 
         out << br. pivot( );
         for( size_t i = 0; i != br. size( ); ++ i )
            out << ", " << br. choice(i) << " -> " << br. target(i); 
         out << " )";
      }
      return;
   }

   std::cout << sel( ) << "\n";
   throw std::logic_error( "print: Don't know to print this instruction" );
}


void interpreter::block::print( std::ostream& out ) const
{
   out << "Block:\n";
   for( size_t i = 0; i != instr. size( ); ++ i )
      out << "   " << i << " :   " << instr. at(i) << "\n";
}


atm::state 
interpreter::program::run_automaton( const identifier& name, 
                                     valorref& val ) const
{
   std::cout << "Running " << name << "\n";

   auto p = val. cached. find( name );
   if( p == val. cached. end( ))
   {
      atm::state q = automata. at( name ). run( *val. thepointer( ) );
      val. cached. emplace( name, q );
      return q;
   } 
   else
      return p -> second;
}

interpreter::program::field_iterator
interpreter::program::resolve( valorref& arg, 
                               field_iterator f1, field_iterator f2 ) const
{
   std::cout << "Resolve:\n";
   std::cout << "   " << arg << "\n";
   for( auto p = f1; p != f2; ++ p )
      std::cout << ( p -> first ) << " : " << ( p -> second ) << "\n";

   // We determine the viable candidates:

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
}



interpreter::valorref
interpreter::program::exec( program::func_iterator func, 
                            std::vector< valorref > actual ) const
{
   if( func -> second. parameters. size( ) != actual. size( ))
      throw std::logic_error( "number of arguments is wrong" );

   auto conf = configuration( this, func );
 
   for( size_t i = 0; i != func -> second. parameters. size( ); ++ i )
      conf. variables. emplace( func -> second. parameters[i]. first,
                                std::move( actual. at(i) ));

restart:
   instruction ins = conf. getinstruction( );
   switch( ins. sel( ))
   {
   case ins_nop:
      ++ conf. index;
      goto restart;
      
   case ins_branch_sel:
      {
         auto br = ins. view_branch_sel( );
         auto res = conf. eval( br. pivot( ));
         std::cout << "res = " << res << "\n";

         for( size_t i = 0; i != br. size( ); ++ i )
         {
            if( br. choice(i) == res. thepointer( ) -> view_selector( ). s( ))
            {
               conf. blk = func -> second. body. find( br. target(i));
               conf. index = 0; 
               goto restart;
            }
         }
         throw std::logic_error( "we need to jump to the default" );
      } 

   }
   std::cout << conf << "\n";
   std::cout << "exec: " << ins << "\n\n";

   throw std::logic_error( "unknown instruction" );

}


void interpreter::program::print( std::ostream& out ) const
{
   out << "Program:\n\n";

   if( functions. size( ))
   {
      out << "Functions:\n";
      for( const auto& func : functions )
         out << func. first << ": " << func. second;
      out << "\n";
   }

   if( fields. size( ))
   {
      out << "Fields:\n";
      for( const auto& fld : fields )
         out << "   " << fld. first << ": " << fld. second << "\n";
      out << "\n";
   }

}

