
#include "configuration.h"
#include "data/constructors.h"
#include "cacher.h"

interpreter::valorref 
interpreter::call( const program* prog, program::userfunc_iterator func,
                   std::vector< valorref > actual )
{
   if( func -> second. parameters. size( ) != actual. size( ))
      throw std::logic_error( "number of arguments is wrong" );

   auto conf = configuration( prog, func );

   for( size_t i = 0; i != func -> second. parameters. size( ); ++ i )
   {
      conf. variables. emplace( func -> second. parnames. at(i),
                                std::move( actual. at(i) ));
   }

restart:
   conf. temporaries. clear( );
   instruction ins = conf. getinstruction( );

   switch( ins. sel( ))
   {
   case ins_nop:
      ++ conf. index;
      goto restart;

   case ins_init:
      {
         auto init = ins. view_init( );
         auto val = conf. eval( init. tm( ));
         std::cout << "val = " << val << "\n";
         if( res. aspointer( ) -> sel( ) != data::dat_u64 )
            throw std::logic_error( "init, not u64" );
         conf. variables. emplace( init. var( ), valorref( flav_val, * res. aspointer( )));
         ++ conf. index;
         goto restart;
      }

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
               if( br. choice(i). view_selector( ). val( ) == pivot. get_sel( ))
               {
                  conf. blk = func -> second. code. find( br. target(i));
                  conf. index = 0;
                  goto restart;
               }
            }
            throw std::logic_error( "we need to jump to the default" );
         }
      }
   }
   std::cout << conf << "\n";
   std::cout << "exec:  " << ins << "\n\n";

   throw std::logic_error( "unknown instruction" );
}



interpreter::valorref
interpreter::configuration::eval( const term& tm ) 
{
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
 
         return p -> second. makereference( );
      }

#if 0
   case tm_const_u64:
      {
         return valorref( flav_constval, 
                     data::tree( data::dat_u64, tm. view_const_u64( ). val( )));
      }
#endif

   case tm_fieldof:
      {
         auto fld = tm. view_fieldof( );
         valorref sub = eval( fld. tm( )); 
         std::cout << sub << "\n";
         auto glb = prog -> fields. lower_bound( fld. name( )); 
            // Greatest lower bound. 

         std::vector< program::field_iterator > candidates;
         cacher ch( prog );

         while( glb != prog -> fields. end( ) && prefix( fld. name( ), glb -> first ))
         {
            if( ch. has( sub. aspointer( ), glb -> second. precond ))
               candidates. push_back( glb ); 
            ++ glb;
         }

         for( const auto& c : candidates )
         {
            std::cout << "   " << ( c -> first ) << "\n";
         }

         if( candidates. size( ) == 0 )
            throw std::logic_error( "no field found" );
         if( candidates. size( ) > 1 )
            throw std::logic_error( "field ambiguous" );

         std::cout << ch << "\n";
         auto index = candidates. front( ) -> second. index; 
         if( sub. flav == flav_ref || sub. flav == flav_constref )
            return valorref( flav_constref, & sub. aspointer( ) -> view_tuple( ). val( index ));
         else
            throw std::logic_error( "dontknow" );
      }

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

   std::cout << "do not know how to evaluate: " << tm << "\n\n";
   std::abort( );
}


void interpreter::configuration::print( std::ostream& out ) const
{
   out << "in function " << ( func -> first );
   out << "[ block " << ( blk -> first ) << ", " << index << " ]\n";
   for( const auto& v : variables )
      out << "   " << v. first << " : " << v. second << "\n";
}

