
#include "configuration.h"
#include "data/constructors.h"
#include "cacher.h"

#if 0

interpreter::valorref 
interpreter::call( const program* prog, 
                   program::function_iterator func, 
                   std::vector< valorref > inputs )
{
   if( func -> second. precond. size( ) != inputs. size( ))
      throw std::logic_error( "number of arguments does not fit" );

   if( func -> second. has< usercode > ( ))
   {
      const auto& thecode = func -> second. get< usercode > ( ); 
      auto conf = configuration( prog, func, std::move( inputs ) );
   restart: 
      conf. temporaries. clear( );

      if( conf. blk == thecode. blocks. end( ))
      {
         std::cout << "undefined block\n";
         std::cout << conf << "\n";
         throw std::logic_error( "stopping" );
      }

      if( conf. index >= conf. blk -> second. size( ))
      {
         std::cout << "fell over the border\n";
         std::cout << conf << "\n";
         throw std::logic_error( "stopping" );
      }

      instruction ins = conf. getinstruction( );

      switch( ins. sel( ))
      {
      case ins_nop:
         ++ conf. index;
         goto restart;

      case ins_branch:
      {
         auto br = ins. view_branch( );
         auto pivot = conf. eval( br. pivot( ));
         std::cout << "pivot = " << pivot << "\n";

         for( size_t i = 0; i + 1 < br. size( ); ++ i )
         {
            if( br. choice(i). sel( ) != br. choice(i+1). sel( ))
               throw std::logic_error( "branch: types differ" );
         }

         if( pivot. sel( ) == data::dat_sel )
         {
            for( size_t i = 0; i != br. size( ); ++ i )
            {
               if( br. choice(i). view_selector( ). val( ) == pivot. view_sel( ))
               {
                  conf. blk = thecode. blocks. find( br. target(i));
                  conf. index = 0;
                  goto restart;
               }
            }
            throw std::logic_error( "we need to jump to the default" );
         }
      }

   case ins_push:
      {
         auto push = ins. view_push( );
         auto val = conf. eval( push. tm( ));
         std::cout << "pushing = " << val << "\n";

         conf. varstack. emplace_back( 
                                   valorref( flav_val, *val. aspointer( )));
         ++ conf. index;
         goto restart;
      }

   case ins_goto:
      {
         auto go = ins. view_goto( );
         conf. blk = thecode. blocks. find( go. target( ));
         conf. index = 0;
         goto restart;
      }
   }

   std::cout << conf << "\n";
   std::cout << "exec:  " << ins << "\n\n";

      throw std::logic_error( "unknown instruction" );
   }

   if( func -> second. has< primitive > ( ))
   {
      std::cout << "deal with the primitive case\n";
      return func -> second. get< primitive > ( ). apply( std::move( inputs ));
   }

}


namespace
{
   using namespace interpreter;

   bool fits( cacher& ch, 
              const std::vector< valorref > & args,
              const std::vector< property > & precond )
   {
      if( args. size( ) != precond. size( ))
         return false;

      for( size_t i = 0; i != args. size( ); ++ i ) 
      {
         if( !ch. has( args[i]. aspointer( ), precond[i] ))
            return false;
      }
      return true;
   }
}


interpreter::valorref
interpreter::configuration::eval( const term& tm ) 
{
   std::cout << "evaluating: " << tm << "\n";

   switch( tm. sel( ))
   {
   case tm_variable:
      {
         size_t ind = tm. view_variable( ). index( );
         if( ind >= varstack. size( ))
         {
            std::cout << "index = " << index << "\n";
            throw std::logic_error( "index out of range" );
         }

         ind = varstack. size( ) - ind - 1;

         switch( varstack[ ind ]. flav )
         {
         case flav_val:
            return valorref( flav_ref, varstack[ ind ]. aspointer( )); 

         }
         throw std::logic_error( "variable: fix this" ); 
      }

   case tm_constant:
      {
         return valorref( flav_constval, 
                   data::tree( tm. view_constant( ). val( )));
      }

   case tm_fieldof:
      {
         auto fld = tm. view_fieldof( );
         valorref sub = eval( fld. tm( )); 
         std::cout << sub << "\n";

         std::vector< program::field_iterator > candidates;
         cacher ch( prog );

         auto it = prog -> fields. lower_bound( fld. name( )); 
         while( it != prog -> fields. end( ) && it -> first == fld. name( ))
         { 
            if( ch. has( sub. aspointer( ), it -> second. precond ))
               candidates. push_back( it ); 
            ++ it;
         }

         for( auto f : candidates )
            std::cout << "   " << ( f -> second ) << "\n";

         if( candidates. size( ) == 0 )
            throw std::logic_error( "no field found" );
         if( candidates. size( ) > 1 )
            throw std::logic_error( "field is ambiguous" );

         std::cout << ch << "\n";

	 auto index = candidates. front( ) -> second. index; 

         if( sub. flav == flav_ref || sub. flav == flav_constref )
            return valorref( flav_constref, & sub. aspointer( ) -> view_tuple( ). val( index ));
         else
            throw std::logic_error( "field: dontknow" );
      }

   case tm_apply:
      {
         auto ap = tm. view_apply( );
         std::cout << ap. name( ) << "\n";
         std::vector< valorref > sub;
         for( size_t i = 0; i != ap. size( ); ++ i )
            sub. push_back( eval( ap. arg(i)) ); 

         for( const auto& s : sub )
            std::cout << "sub = " << s << "\n";

         std::vector< program::function_iterator > candidates;
         cacher ch( prog );

         auto it = prog -> functions. lower_bound( ap. name( ));
         while( it != prog -> functions. end( ) && it -> first == ap. name( ))
         {
            if( fits( ch, sub, it -> second. precond )) 
               candidates. push_back( it );
            ++ it;
         }

         std::cout << "candidates for apply " << ap. name( ) << ":\n";
         for( auto f : candidates )
            std::cout << "   " << ( f -> second ) << "\n";

         if( candidates. size( ) == 0 )
            throw std::runtime_error( "no candidate found" );

         if( candidates. size( ) > 1 )
            throw std::runtime_error( "more than one candidate" );

         return call( prog, *candidates. begin( ), std::move( sub )); 

      }
   }

   std::cout << "do not know how to evaluate: " << tm << "\n\n";
   std::abort( );
}


void interpreter::configuration::print( std::ostream& out ) const
{
   if( blk != func -> second. get< usercode > ( ). blocks. end( )) 
      out << "block " << ( blk -> first ) << ", " << index << "\n";
   else
      out << "invalid block\n";

   for( const auto& v : varstack )
      out << "   " << v << "\n";
}

#endif
