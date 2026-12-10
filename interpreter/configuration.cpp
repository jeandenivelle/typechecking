
#include "configuration.h"
#include "data/constructors.h"
#include "cacher.h"

interpreter::valorref 
interpreter::call( const program* prog, 
                   program::function_iterator func, 
                   std::vector< valorref > actual )
{
   if( func -> second. pars. size( ) != actual. size( ))
      throw std::logic_error( "number of arguments is wrong" );

   auto conf = configuration( prog, func );

   if( func -> second. has< usercode > ( ))
   {

      std::cout << "can be called\n";

   }
#if 0
   for( size_t i = 0; i != func -> parnames. size( ); ++ i )
   {
      conf. variables. emplace( func -> parnames. at(i), 
                                std::move( actual. at(i) ));
   }

restart:
   conf. temporaries. clear( );

   if( conf. blk == func -> code. end( ))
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
                  conf. blk = func -> code. find( br. target(i));
                  conf. index = 0;
                  goto restart;
               }
            }
            throw std::logic_error( "we need to jump to the default" );
         }
      }

   case ins_init:
      {
         auto init = ins. view_init( );
         auto val = conf. eval( init. tm( ));
         std::cout << "initval = " << val << "\n";

         conf. variables. emplace( init. var( ), 
                                   valorref( flav_val, *val. aspointer( )));
         ++ conf. index;
         goto restart;
      }

   case ins_goto:
      {
         auto go = ins. view_goto( );
         conf. blk = func -> code. find( go. target( ));
         conf. index = 0;
         goto restart;
      }
   }
   std::cout << conf << "\n";
   std::cout << "exec:  " << ins << "\n\n";
#endif
   throw std::logic_error( "unknown instruction" );
}


interpreter::valorref
interpreter::configuration::eval( const term& tm ) 
{
   std::cout << "evaluating: " << tm << "\n";

   switch( tm. sel( ))
   {
   case tm_variable:
      {
         auto p = variables. find( tm. view_variable( ). var( ));
         if( p == variables. end( ))
         {
            std::cout << "variable: " << tm. view_variable( ). var( ) << "\n";
            throw std::logic_error( "did not find variable" );
         }

         std::cout << ( p -> second ) << "\n"; 
         switch( p -> second. flav )
         {
         case flav_val:
            return valorref( flav_ref, p -> second. aspointer( )); 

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

         auto f = prog -> fields. lower_bound( fld. name( )); 
         while( f != prog -> fields. end( ) && f -> first == fld. name( ))
         { 
            if( ch. has( sub. aspointer( ), f -> second. precond ))
               candidates. push_back(f); 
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

         std::set< size_t > candidates;
         cacher ch( prog );

          
#if 0
      // All very nice, but it must be rewritten:
   case tm_eq64:
   case tm_ne64:
   case tm_lt64:
   case tm_gt64:
   case tm_le64:
   case tm_ge64:
      {
         auto cmp = tm. view_cmp_u64( );
         valorref sub1 = eval( cmp. tm1( ));
         valorref sub2 = eval( cmp. tm2( ));
         auto c = sub1. get_u64( ) <=> sub2. get_u64( );
         switch( tm. sel( ))
         {
         case tm_eq64:
            return valorref( flav_val, data::constr_bool( is_eq(c)) );
         case tm_ne64:
            return valorref( flav_val, data::constr_bool( is_neq(c)) );
         case tm_lt64:
            return valorref( flav_val, data::constr_bool( is_lt(c)) );
         case tm_gt64:
            return valorref( flav_val, data::constr_bool( is_gt(c)) );
         case tm_le64:
            return valorref( flav_val, data::constr_bool( is_lteq(c)) );
         case tm_ge64:
            return valorref( flav_val, data::constr_bool( is_gteq(c)) );
         }
      }
#endif
      }
   }

   std::cout << "do not know how to evaluate: " << tm << "\n\n";
   std::abort( );
}


void interpreter::configuration::print( std::ostream& out ) const
{
   if( blk != func -> second. get< usercode > ( ). code. end( )) 
      out << "block " << ( blk -> first ) << ", " << index << "\n";
   else
      out << "invalid block\n";

   for( const auto& v : variables )
      out << "   " << v. first << " : " << v. second << "\n";
}

