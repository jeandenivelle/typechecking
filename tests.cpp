
#include "tests.h"
#include "data/constructors.h"

#include "parsing/parser.h"

#if 0

intermediate::function tests::mixing( )
{
   using namespace intermediate;

   point p;
   statement nop = statement( stat_nop, p ++ );

   // Create a few variables:

   variable m0 = { 'm', 0 };
   variable m1 = m0. succ( );
   variable m2 = m1. succ( );

   variable alpha0 = { 'a', 0 }; 
   variable alpha1 = alpha0. succ( );
   variable alpha2 = alpha1. succ( ); 

   variable beta0 = { 'b', 0 };
   variable beta1 = beta0. succ( );
   variable beta2 = beta1. succ( );

   variable gamma0 = { 'g', 0 };
   variable gamma1 = gamma0. succ( );

   variable succ = { 's', 0 };

   auto ffunc = finfunc< usel, bool, usel::hash, usel::equal_to > 
      ( false, {{ usel( "?succ" ), true }} );

   
#if 0
   auto propSucc = regexp::expr( regexp::tuple, 
      { regexp::expr( regexp::flt_sel, ffunc ) 
        regexp::expr( regexp::ref_ident, exactident( identifier( ) + "nat", 0 )) } );
#endif

   auto propEven = regexp::expr( regexp::ref_ident, identifier( ) + "even" );

   std::vector< statement > res;
      // It will be collected into a single block at the end. 

   std::vector< statement > rep;
   rep. push_back( statement( stat_assign, p ++, alpha0, 
                             flatterm( flat_some_bool )));

#if 0
   rep. push_back( statement( stat_nop, p ++ ));
   rep. push_back( statement( stat_assign, p ++, beta0, 
                    flatterm( flat_field, m0, exactident( identifier( ) + "op", 0 ), { } )));

   rep. push_back( statement( stat_assign, p ++, gamma0, 
                             flatterm( flat_selconst, constr_sel( "zero" ))));

   rep. push_back( statement( stat_assign, p ++, gamma1, 
                              flatterm( flat_eq, beta0, gamma0 )));

   std::vector< statement > bl1;
   bl1. push_back( statement( stat_istrue, p ++, alpha0 ));
   bl1. push_back( statement( stat_istrue, p ++, gamma1 ));
#endif
#if 0

   {
#if 0
      auto c1 = statement( stat_block, p ++, 
         { statement( stat_iffalse, p ++, alpha0 ),
           statement( stat_goto, p ++, label( "dec", 0 )) } );

      auto c2 = statement( stat_block, p ++, 
         { statement( stat_iftrue, p ++, alpha0 ),
           statement( stat_goto, p ++, label( "inc", 0 )) } );

      auto cond = statement( stat_branch, p ++, { c1, c2 } );

      c1 = statement( stat_block, p ++,
         { statement( stat_iftrue, p ++, beta2 ),
           statement( stat_goto, p ++, label( "inc", 0 )) } );

      c2 = statement( stat_block, p ++,
         { statement( stat_iffalse, p ++, beta2 ), cond } );

      cond = statement( stat_branch, p ++, { c1, c2 } );
 
      auto op = statement( stat_assign, p ++, beta0, flatterm( flat_field, m0, 0, { } ));

      auto start = statement( stat_block, p ++,
         { nop, abool, nop, op, zero, cmp, cond } );

      auto ret = statement( stat_return, p ++,  m0 );

      ret = statement( stat_resolve, p ++, { { precond( {{ m0, propEven }} ), ret } } );

      start = statement( stat_branch, p ++, { ret, start } );

      bod. code. insert( { label( "start", 0 ), start } );    
#endif
   }

#if 0
   // The decrement loop:

   {
      auto dec = statement( stat_assign, p ++, m0,
      flatterm( flat_field, m1, 1, {} ));

      auto req = statement( stat_resolve, p ++, { { precond( {{m1,propSucc}} ), dec } } );
      dec = statement( stat_assign, p ++, m1, 
                       flatterm( flat_field, m0, 1, {} ));

      dec = statement( stat_block, p ++, { dec, req } );
      req = statement( stat_resolve, p ++, 
                 { { precond( { { m0, propSucc }} ), dec } } ); 

      auto restart = statement( stat_goto, p ++, label( "start", 0 ));

      dec = statement( stat_block, p ++, { req, restart } );
      bod. code. insert( { label( "dec", 0 ), dec } );
   }
 
   // The increment loop:

   {
      auto inc1 = statement( stat_assign, p ++, succ,
         flatterm( flat_selconst, usel( "?succ" )));

      auto inc2 = statement( stat_assign, p ++, m1,
         flatterm( flat_scal, { succ, m0 } ));
 
      auto inc3 = statement( stat_assign, p ++, m0,
         flatterm( flat_scal, { succ, m1 } )); 

      auto restart = statement( stat_goto, p ++, label( "start", 0 ));

      auto inc = statement( stat_block, p ++, { inc1, inc2, inc3, restart } );

      bod. code. insert( { flowgraph::label( "inc", 0 ), inc } );
   }
#endif
#endif
   res. push_back( statement( stat_repeat, p ++, rep. begin( ), rep. end( )));

   return function( statement( stat_block, p ++, res.begin( ), res. end( )),
                    regexp::expr( regexp::type_unit ));

}

#endif


intermediate::function tests::repeated( )
{
#if 0
   flowgraph::point p;
   flowgraph::statement nop = flowgraph::statement( flowgraph::stat_nop, p ++ );

   using namespace flowgraph;

   auto x1 = variable( 'x', 1 );
   auto x2 = variable( 'x', 2 );

   auto a1 = variable( 'a', 1 );
   auto a2 = variable( 'a', 2 );
   auto a3 = variable( 'a', 3 );
   auto a4 = variable( 'a', 4 );

   auto b1 = variable( 'b', 1 );
   auto b2 = variable( 'b', 2 );
   auto b3 = variable( 'c', 3 );

   auto s1 = statement( stat_assign, p++, a1, flatterm( flat_field, x1, 0, { } ));
   auto s2 = statement( stat_assign, p++, a2, flatterm( flat_field, x2, 0, { } ));

   auto eq = statement( stat_assign, p++, b1, flatterm( flat_eq, a1, a2 ));

   auto cnd1 = statement( stat_iftrue, p ++, b1 );

   auto s3 = statement( stat_assign, p++, a3, flatterm( flat_field, x1, 0, { } ));

   auto s4 = statement( stat_assign, p++, b2, flatterm( flat_selconst, usel( "zero" )));
   auto s5 = statement( stat_assign, p++, b3, flatterm( flat_eq, a3, b2 ));

   auto cnd2 = statement( stat_iftrue, p++, b3 );

   auto s6 = statement( stat_assign, p++, a4, flatterm( flat_field, x2, 0, { } ));

   auto res = statement( stat_resolve, p ++, 
       { { precond( {{ a4, regexp::expr( regexp::sel_const, usel( "zero" )) }} ), 
              statement( stat_return, p ++, a4 ) }} );

   auto fin = statement( stat_block, p ++, { s1, s2, eq, cnd1, s3, s4, s5, cnd2, s6, res } ); 

   std::cout << fin << "\n";
#endif

}

// Adjective conversion in an array:

intermediate::function tests::arrayconv( )
{
#if 0
   using namespace intermediate; 

   point p;

   auto x0 = variable( 'x', 0 );
   auto i0 = variable( 'i', 0 );
   auto j0 = variable( 'j', 0 );
 
   auto a0 = variable( 'a', 0 );  
   auto b0 = variable( 'b', 0 );
   auto g0 = variable( 'g', 0 );

   auto d0 = variable( 'd', 0 );
   auto e0 = variable( 'e', 0 );

   auto propA = regexp::expr( regexp::ref_ident, identifier( ) + "A" );
   auto propB = regexp::expr( regexp::ref_ident, identifier( ) + "B" );
   auto propAllA = regexp::forall( { propA } );
   auto propAllB = regexp::forall( { propB } );

   std::vector< statement > res;
      // It will be collected into a single block at the end. 

   res. push_back( statement( stat_assign, p ++, i0,  
                              flatterm( flat_u64const, (size_t) 0 )));
 
   res. push_back( statement( stat_assign, p ++, a0, flatterm( flat_len, x0 )));
   res. push_back( statement( stat_assign, p ++, b0, flatterm( flat_lt, i0, a0 )));
   res. push_back( statement( stat_assign, p ++, g0, flatterm( flat_not, b0 )));

   std::vector< statement > rep;
      // Will be a repeat.

   rep. push_back( statement( stat_isfalse, p ++, g0 ));

#if 0 
   rep. push_back( statement( stat_resolve, p ++, { statement( stat_assign, p ++, d0, 
                              flatterm( flat_field, x0, 
                                  exactident( identifier( ) + "f", 0 ), i0 )) } ));

#endif
   {
#if 0 
      auto call = statement( stat_assign, p ++, e0, flatterm( flat_call,
                             exactident( identifier( ) + "F", 0 ), { d0 } )); 
#endif
      std::vector< variable > var = { d0 };
      std::vector< regexp::expr > prec = { propA };

      // rep. push_back( statement( stat_resolve, p ++, { call } ));

#if 0
      rep. push_back( statement( stat_update, p ++, x0, 
                                 exactident( identifier() + "f", 0 ),
                                 { i0 }, e0 ));
#endif

      rep. push_back( statement( stat_assign, p ++, j0, 
                              flatterm( flat_u64const, (size_t) 1 )));
      rep. push_back( statement( stat_assign, p ++, i0, flatterm( flat_add, i0, j0 )));
      rep. push_back( statement( stat_comment, p ++, "prepare for the next test" ));

      rep. push_back( statement( stat_assign, p ++, a0, flatterm( flat_len, x0 )));
      rep. push_back( statement( stat_assign, p ++, b0, flatterm( flat_lt, i0, a0 )));
      rep. push_back( statement( stat_assign, p ++, g0, flatterm( flat_not, b0 )));
   }

   res. push_back( statement( stat_repeat, p ++, rep. begin( ), rep. end( )));
   res. push_back( statement( stat_istrue, p ++, g0 ));  
   res. push_back( statement( stat_resolve, p ++, { statement( stat_return, p ++, x0 ) } ));

   return function( statement( stat_block, p ++, res.begin( ), res. end( )),
                    propAllB );
#endif
}


void tests::add_nat( regexp::defmap& defs, interpreter::program& prog )
{
   using namespace regexp;

   auto zero = expr( flt_sel, { false, {{ usel( "?zero" ), true }} } );
   // zero = tuple( { zero } );
 
   auto succ = expr( flt_sel, { false, {{ usel( "?succ" ), true }} } );
   succ = tuple( { succ, expr( ref_ident, identifier( ) + "nat" ) } );

   auto nat = identifier( ) + "nat";
   defs. insert( { nat, expr( log_or, { zero, succ } ) } );

   succ = expr( flt_sel, { false, {{ usel( "?succ" ), true }} } );
   succ = tuple( { succ, expr( ref_ident, identifier( ) + "odd" ) } );
   auto even = identifier( ) + "even";
   defs. insert( { even, expr( log_or, { zero, succ } ) } );
  
   succ = selectors( { usel( "?succ" ) } ); 
   succ = tuple( { succ, expr( ref_ident, identifier( ) + "even" ) } );
   auto odd = identifier( ) + "odd";
   defs. insert( { odd, succ } );
}



void tests::add_fol( regexp::defmap& defs, interpreter::program& prog )
{
   using namespace regexp;
 
   auto fol = identifier( ) + "fol"; 
   defs. emplace( fol + "variable", regexp::forall( { any_char( ) } ));

   auto term = fol + "term";

   {
      auto db = tuple( { selectors( { usel( "?debruijn" ) } ), 
                                      any_u64( ) } );

      auto appl = 
         tuple( { selectors( { usel( "?appl" ) } ),
                  expr( ref_ident, fol + "variable" ),
                  regexp::forall( { expr( ref_ident, fol + "term" ) } ) 
                } 
           );

      defs. emplace( term + "debruijn", std::move( db ));
      defs. emplace( term + "appl", std::move( appl ));

      defs. emplace( term, expr( log_or, { expr( ref_ident, term + "debruijn" ),
                                           expr( ref_ident, term + "appl" ) } )); 
   } 

   {
      auto sort = fol + "sort";

      defs. emplace( sort + "prop", selectors( { usel( "?prop" ) } ));
      defs. emplace( sort + "def", 
         tuple( { selectors( { usel( "?def" ) } ),  
                  expr( ref_ident, fol + "variable" ) } ));

      defs. emplace( sort + "prim",  
         expr( log_or, 
         {
            expr( ref_ident, sort + "prop" ),
            expr( ref_ident, sort + "def" )
         } )); 
 
      defs. emplace( sort, 
         tuple( { expr( ref_ident, sort + "prim" ),
                  regexp::forall( { expr( ref_ident, sort + "prim" ) } ) } ));
   } 

   defs. emplace( fol + "atom", 
      tuple( { selectors( { usel( "?atom" ) } ), 
               expr( ref_ident, fol + "variable" ), 
               regexp::forall( { expr( ref_ident, fol + "term" ) } ) } ));

   defs. insert( { fol + "unary",
      tuple( { selectors( { usel( "?not" ) } ),
               expr( ref_ident, fol + "form" ) } ) } );

   defs. insert( { fol + "binary",
      tuple( { selectors( { usel( "?implies" ), usel( "?equiv" ) } ),
               expr( ref_ident, fol + "form" ),
               expr( ref_ident, fol + "form" ) } ) } );

   defs. insert( { fol + "nary",
      tuple( { selectors( { usel( "?and" ), usel( "?or" ) } ),
               forall( { expr( ref_ident, fol + "form" ) } ) } ) } );

   defs. insert( { fol + "equality",
      tuple( { selectors( { usel( "?equals" ) } ),
               expr( ref_ident, fol + "term" ),
               expr( ref_ident, fol + "term" ) } ) } );

   auto varsort = tuple( { expr( ref_ident, fol + "variable" ),
                           expr( ref_ident, fol + "sort" ) } );

   defs. emplace( fol + "varsort", std::move( varsort ));

   defs. insert( { fol + "quant",
      tuple( { selectors( { usel( "?forall" ), usel( "?exists" ) } ),
               forall( { expr( ref_ident, fol + "varsort" ) } ), 
               expr( ref_ident, fol + "form" ) } ) } );

   defs. insert( { fol + "form",
      expr( log_or, { expr( ref_ident, fol + "atom" ),
                      expr( ref_ident, fol + "equality" ),
                      expr( ref_ident, fol + "unary" ),
                      expr( ref_ident, fol + "binary" ),
                      expr( ref_ident, fol + "nary" ),
                      expr( ref_ident, fol + "quant" ) } ) } );

   using namespace interpreter;

   // Term:

   prog. insert( identifier( ) + "sel", fielddef( fld_scalar, { fol, fol + "term" }, 0 ));
   prog. insert( identifier( ) + "index", fielddef( fld_scalar, { fol, fol + "term" + "debruijn" }, 1 ));
   prog. insert( identifier( ) + "func", fielddef( fld_scalar, { fol, fol + "term" + "appl" }, 1 ));
   prog. insert( identifier( ) + "sub", fielddef( fld_repeated, { fol, fol + "term" + "appl" }, 2 ));

   // Form:

   prog. insert( identifier( ) + "sel", fielddef( fld_scalar, { fol, fol + "form" }, 0 ));

   prog. insert( identifier( ) + "pred", fielddef( fld_scalar, { fol, fol + "term" + "atom" }, 1 ));
   prog. insert( identifier( ) + "sub", fielddef( fld_repeated, { fol, fol + "term" + "atom" }, 2 ));

   prog. insert( identifier( ) + "sub1", fielddef( fld_scalar, { fol, fol + "equality" }, 1 ));
   prog. insert( identifier( ) + "sub2", fielddef( fld_scalar, { fol, fol + "equality" }, 2 ));

   prog. insert( identifier( ) + "sub", fielddef( fld_scalar, { fol, fol + "unary" }, 1 ));

   prog. insert( identifier( ) + "sub1", fielddef( fld_scalar, { fol, fol + "binary" }, 1 ));
   prog. insert( identifier( ) + "sub2", fielddef( fld_scalar, { fol, fol + "binary" }, 2 ));

   prog. insert( identifier( ) + "sub", fielddef( fld_repeated, { fol, fol + "term" + "nary" }, 2 ));
}


void tests::add_modal( regexp::defmap& defs, interpreter::program& prog )
{
#if 0
   std::cout << "Adding adjectives on modal formula:\n";

   using namespace ast;

   auto tr = tree( new expr( op_or( ),
         { tree( new constant( selector( "?true" ))),
           tree( new constant( selector( "?false" ))) } ));

   auto nullaryF = exactname( "nullaryF" );
   sys. insert( { nullaryF, 
                  adj::def( decldef( -1, 0, vis_global ),
                            new type::fullident( "modal" ), tr ) } );
#endif 
}


void tests::add_types( regexp::defmap& defs, interpreter::program& prog )
{
   using namespace regexp;

   auto standard = identifier( ) + "std";
   defs. insert( { standard + "bool", any_bool( ) } );
   defs. insert( { standard + "char", any_char( ) } ); 
   defs. insert( { standard + "selector", any_selector( ) } ); 
   defs. insert( { standard + "u64", any_u64( ) } );
   defs. insert( { standard + "integer", any_integer( ) } );
   defs. insert( { standard + "double", any_double( ) } );

   prog. insert( identifier( ) + "add", 
      interpreter::function( 
         { { standard, standard + "u64" },
           { standard, standard + "u64" }
         }, 
         interpreter::flav_val, { standard, standard + "u64" },
         interpreter::prim_add )
   );

   auto fol = identifier( ) + "fol";

   prog. insert( identifier( ) + "size",
      interpreter::function(
         { { fol, fol + "form" } },
         interpreter::flav_val, { standard, standard + "u64" },
         interpreter::primitive( interpreter::prim_size, 1 ))
   );

}


data::tree
tests::nat( unsigned int n )
{
   auto res = data::constr_sel( "?zero" );
   // res = data::tuple( { res } ); 
   while( n != 0 )
   {
      res = data::constr_tuple( { data::constr_sel( "?succ" ), res } ); 
      -- n;
   }
   return res;
}

data::tree tests::formula( )
{
   // forall x : p(x,0).

   auto zero = data::constr_string( "zero" );


   zero = data::constr_tuple( 
      { data::constr_sel( "?appl" ), zero, 
        data::constr_array( {} ) } );

   auto db = data::constr_u64(0);
   db = data::constr_tuple( { data::constr_sel( "?debruijn" ), db } );

   auto p = data::constr_string( "p" );

   p = data::constr_tuple( 
      { data::constr_sel( "?atom" ), p, 
        data::constr_array( { zero, db } ) } );

   // We need the sort of natural numbers:

   auto s = data::constr_tuple(
      { data::constr_sel( "?def" ), 
        data::constr_string( "Nat" )
      } );

   s = data::constr_tuple( { s, data::constr_array( { } ) } );

   auto vt = data::constr_tuple( { data::constr_string( "x" ), s } );

   return data::constr_tuple( 
      { data::constr_sel( "?forall" ), data::constr_array( { vt } ), p } );
}


void tests::add_outermost( interpreter::program& prog )
{
   using namespace interpreter;

   auto folid = identifier( ) + "fol";
   auto standard = identifier( ) + "std";

   interpreter::usercode outermost;

   {
      block start; 

      start. append( instruction( ins_create ));
      start. append( instruction( ins_ref, (size_t) 3 ));

      start. append( instruction( ins_cref_scalfield, 0, identifier( ) + "used" ));
         // Of #0, and pops it.

      start. append( instruction( ins_comment, "initializes the variable above (with a cref)" ));

      start. append( instruction( ins_comment, "preparing for the call of apply" ));
      start. append( instruction( ins_create ));
      start. append( instruction( ins_ref, (size_t) 4 ));
      start. append( instruction( ins_extr, (size_t) 4 ));
      start. append( instruction( ins_ref, (size_t) 4 ));
      start. append( instruction( ins_call, (size_t) 3, identifier( ) + "apply", 3 ));
#if 0
      auto br = instruction(
         ins_branch, 
         term( tm_fieldof,
            term( tm_variable, 2 ), 
            identifier( ) + "sel" ),
            100u, 
            { { data::constr_sel( "?equals" ), 1u },
              { data::constr_sel( "?forall" ), 2u }} );
      init. append( std::move( br ));
      lift. blocks. emplace( 0, std::move( init ));
#endif
      std::cout << start << "\n";
   }

#if 0
   {
      block quant;
      quant. append( instruction( ins_nop ));
      quant. append( instruction( ins_push, 
                        term( tm_constant, data::constr_u64(0) ) ));
      quant. append( instruction( ins_goto, 3u ));

      lift. blocks. emplace( 2, std::move( quant ));
   }

   {
      block quantloop;
      quantloop. append( instruction( ins_nop ));
      quantloop. append( instruction( ins_push,
                        term( tm_apply, 
                           { term( tm_variable, 0 ),
                             term( tm_apply, { term( tm_variable, 3 ) },
                                   identifier( ) + "size" ) },
                             identifier( ) + "lt" ) ));
     
      lift. blocks. emplace( 3u, std::move( quantloop ));
   }

   prog. insert( identifier( ) + "lift", 
      interpreter::function( 
         { { folid + "form", folid + "form" },
           { standard + "u64", standard + "u64" },
           { standard + "u64", standard + "u64" } },
         flav_val, { folid + "form", folid + "form" }, 
         std::move( lift ))
   );
#endif
 
}


parsing::ast
tests::callparser( )
{
   lexing::filereader read( &std::cin, "std::cin" );
   parsing::tokenizer tok( std::move( read ));

   // test( tok );

   std::vector< parsing::error > errors;
   identifier toplevelspace;
   std::optional< identifier > filespace;
   parsing::parser prs( errors, toplevelspace, filespace, tok );

   prs. debug = 2; 
   std::cout << "starting\n";

   parsing::symbol sym = prs. parse( parsing::sym_File, std::cout );
   std::cout << "parser returned " << sym << "\n";

}

