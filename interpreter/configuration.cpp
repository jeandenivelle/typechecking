
#include "configuration.h"
#include "data/constructors.h"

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

#if 0
   case ins_init_u64:
      {
         auto init = ins. view_init_u64( );
         auto res = conf. eval( init. tm( ));
         std::cout << "res = " << res << "\n";
         if( res. aspointer( ) -> sel( ) != data::dat_u64 )
            throw std::logic_error( "init, not u64" );
         conf. variables. emplace( init. var( ), valorref( flav_val, * res. aspointer( )));
         ++ conf. index;
         goto restart;
      }
#endif
  case ins_branch:
      {
         auto br = ins. view_branch( );
         auto res = conf. eval( br. pivot( ));
         std::cout << "res = " << res << "\n";
#if 0
         for( size_t i = 0; i != br. size( ); ++ i )
         {
            if( br. choice(i) == res. get_sel( ))
            {
               conf. blk = func -> second. body. find( br. target(i));
               conf. index = 0;
               goto restart;
            }
         }
         throw std::logic_error( "we need to jump to the default" );
#endif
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
#if 0
         auto f = prog -> fields. equal_range( fld. name( )); 
         auto picked = prog -> resolve( sub, f. first, f. second );
         if( picked == f. second )
            throw std::logic_error( "could not pick" ); 
         std::cout << picked -> second << "\n";
         size_t index = ( picked -> second ). index;

         if( sub. flav == flav_ref || sub. flav == flav_constref )
            return valorref( flav_constref, & sub. aspointer( ) -> view_tuple( ). val( index ));
         else
            throw std::logic_error( "dontknow" );
#endif
      }

#if 0
      // All nice, but must be rewritten:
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

   std::cout << "did not know how to evaluate: " << tm << "\n\n";
   std::abort( );
}


void interpreter::configuration::print( std::ostream& out ) const
{
   out << "in function " << ( func -> first );
   out << "[ #" << ( blk -> first ) << ", " << index << " ]\n";
   for( const auto& v : variables )
      out << "   " << v. first << " : " << v. second << "\n";
}

