
%startsymbol File EOF

%infotype{ location } 

%symbol                            EOF 
%symbol                            EMPTY
%symbol                            COMMENT EOFINCOMMENT
%symbol{ std::string }             VARIABLE
%symbol{ std::string }             SCANERROR TABSPACECONFL UNKNOWNLEVEL
%symbol{ std::string }             FILEERROR
%symbol                            WHITESPACE 
%symbol                            NL INDENT OUTDENT

%symbol{ }                         UNITCONST
%symbol{ bool }                    BOOLCONST
%symbol{ char }                    CHARCONST
%symbol{ uint64_t }                U64CONST 
%symbol{ bigint }                  INTEGERCONST
%symbol{ double }                  DOUBLECONST 
%symbol{ usel }                    SELECTORCONST
%symbol{ std::string }             STRINGCONST 

%symbol                            PREFIX       // The word 'prefix'. 
%symbol                            CLIQUE       // The word 'clique'
%symbol                            POLYMORPHIC  // The word 'polymorphic'
%symbol                            END          // The word 'end'

%symbol                            LPAR RPAR LBRACE RBRACE LBRACKET RBRACKET 
%symbol                            COLON SEMICOLON QUESTION COMMA DOT

%symbol                            DEF        // :=
%symbol                            ARROW      // => 
%symbol                            ASSIGN     // = 

%symbol                            SEPARATOR  // ::

%symbol                            WITH       // @
 
%symbol                            ADD SUB MUL TRUEDIV MOD POW 
%symbol                            IADD ISUB IMUL ITRUEDIV IMOD IPOW 
%symbol                            EQ NE LT GT LE GE CMP EL
                                      // CMP is two-way comparison,
                                      // the space ship operator. 
                                      // EL is the word 'in'. 
%symbol                            READ WRITE
%symbol                            NOT OR AND
                                      // Used in adjectives and 
                                      // as logical operators. 
%symbol                            PLUSPLUS MINUSMINUS
%symbol                            LEN   // '#' 
%symbol                            WHILE FOR IF ELSE SWITCH SCOPE
%symbol                            RESTART EXIT RETURN ABORT
%symbol                            USING PROPERTY
%symbol                            STRUCT 
%symbol                            FUNCTION CONSTANT CONSTRUCTOR
%symbol                            VISIBLE HIDDEN 
%symbol                            BOOL SELECTOR CHAR U64 INTEGER DOUBLE 

%symbol{ std::set< std::string > } DeclAttrs 

 
%symbol { identifier }             Identifier

%symbol                            Prefix

%symbol          ExprType ExprTypeList 
%symbol          ContextParList PropertyDef OptEnd OptNL 
%symbol          StructDef
%symbol { ast }       Expr Expr2 Expr3 Expr4 Expr5 
%symbol { ast }       Expr10 Expr11 Expr12 Expr13 Expr14
%symbol { ast }       Expr20 Expr21 Expr22
%symbol { ast }       Expr30
%symbol { std::vector< ast > }  Args
%symbol          OptIdentifier

%symbol                   ProgSeq 
%symbol                   Clique Polymorphic
%symbol                   CliqueSeq PolymorphicSeq ExprTypeListNE 
%symbol{ ast }                        FieldDecl
%symbol{ std::vector< ast > }         SimpleFieldLine
%symbol{ ast }                        SimpleFieldSeq
%symbol{ ast }                        SimpleType 
%symbol                   ConstantDef
%symbol                   FunctionDef 
%symbol                   Parameters ParameterLine Parameter
%symbol          FunctionBody
%symbol          ConstructorDef
%symbol          Statements Statement StatementLine SimpleStatement
%symbol          CaseSeq File FuncHeader 
%symbol{ ast }         Property Property2 Property3 Property4 Property5
%symbol{ ast }         Type
%symbol{ std::vector< std::pair< ast, ast >> } OptionSeq 
%symbol                      Using
%symbol                      VarSeq

%parameter{ std::vector< error > }             errors 
%parameter{ identifier }                       toplevelspace
%parameter{ std::optional< identifier > }      filespace 
                           // toplevelspace already added 
%parameter{ tokenizer  }                   source

%parsercode_h{ #include "tokenizer.h" }
%parsercode_h{ #include "error.h" } 

%parsercode_cpp{ 


}

%symbolcode_h{ #include <math.h> }
%symbolcode_h{ #include <vector> } 
%symbolcode_h{ #include <set> } 
%symbolcode_h{ #include "ast.h" }
%symbolcode_h{ #include "location.h" } 
%symbolcode_h{ #include "identifier.h" }
%symbolcode_h{ #include "util/bigint.h" }
%symbolcode_h{ #include "usel.h" }

%symbolcode_cpp{
   void print_attr( const std::vector< parsing::ast > & vect, std::ostream& out )
   {
      out << "length =" << vect. size( ); 
   }
}


%symbolcode_cpp{
   void print_attr( 
      const std::vector< std::pair< parsing::ast, parsing::ast >> & vect,
      std::ostream& out )  
   {
      out << "length =" << vect. size( );
   }
}

%symbolcode_cpp{
   void print_attr( const std::set< identifier > & set, std::ostream& out )
   {
      print_range( set. begin( ), set. end( ), '{', '}', out );
   }
}


// We provided own error function, see above. 

// Namespaces of symbol, tokenizer and parser.

%symbolspace parsing
%parserspace parsing

%source{ source. read( ); } 
   // Source from where the symbols come.

%rules

File => Prefix ProgSeq 
     ; 

Prefix => PREFIX ASSIGN Identifier:id NL
   {
      // filespace = toplevelspace;  
      // for( auto id : a ) filespace. value( ). push_back(id);
   }
       | PREFIX NL 
       ;

ProgSeq => ProgSeq StructDef 
         | ProgSeq PropertyDef 
         | ProgSeq FunctionDef 
         | ProgSeq ConstantDef
         | ProgSeq Clique
         | ProgSeq DEF Expr10 : e NL 
{
   std::cout << "\n\n";
   std::cout << "EXPRESSION: " << e << "\n\n\n";
}

         | ProgSeq Polymorphic
         | ProgSeq Using
         |
         ;

Clique  => CLIQUE COLON NL INDENT CliqueSeq OUTDENT OptEnd ; 

CliqueSeq => CliqueSeq StructDef
           | CliqueSeq FunctionDef
           | CliqueSeq PropertyDef
           | CliqueSeq ConstantDef
           | CliqueSeq Using 
           |
           ;

Polymorphic => POLYMORPHIC VarSeq COLON NL 
               INDENT PolymorphicSeq OUTDENT OptEnd
               ;

PolymorphicSeq => PolymorphicSeq FunctionDef 
                | PolymorphicSeq StructDef 
                ; 

%skip
//  UsingDirective  => USING VARIABLE DEF Identifier TemplArgs
//                     ;

%endskip

Identifier => VARIABLE : var 
   { return identifier( ) + std::move( var ); } 
          | Identifier : id SEPARATOR VARIABLE : var
   { id += std::move( var ); return id; } 
          ;

OptEnd    => END NL 
|
;

Type => SELECTOR           { return ast( type_selector ); } 
     |  Identifier : id    { return ast( type_ident, std::move( id )); } 
     ;


Property => Property2 : prop 
   { return prop; } 
| Property : prop1 OR Property2 : prop2         
   { return ast( prop_or, { prop1, prop2 } ); } 
;

Property2 => Property3 : prop
   { return prop; }  
| Property2 : prop1 AND Property3 : prop2 
   { return ast( prop_and, { prop1, prop2 } ); } 
;
Property3 => Property4 : prop 
   { return prop; } 
| Property3 : prop1 MUL Property4 : prop2 
   { return ast( prop_concat, { prop1, prop2 } ); } 
;

Property4 => Property5 : prop
   { return prop; }
| Property5 : prop NOT
   { return ast( prop_forall, prop ); }
;

Property5 => Identifier:id     
   { return ast( prop_ident, id ); } 
| SELECTORCONST : sel 
   { return ast( prop_selconst, sel ); } 
| DOT VARIABLE:fld LPAR Property : prop RPAR 
   { return ast( prop_fieldhas, prop, identifier( ) + fld ); }  
;

%skip

           ;

OrderedConst => BOOLCONST : b                               { return new ast::constant<bool> (b); } 
             | CHARCONST : c                                { return new ast::constant<char> (c); } 
             | INTEGERCONST : i                             { return new ast::constant<bigint> (i); } 
             ;

%endskip

PropertyDef  => PROPERTY Identifier COLON Type DEF NL 
                INDENT Property : prop NL OUTDENT OptEnd
{ std::cout << "\n\n";
  std::cout << "PROPERTY:  " << prop << "\n\n"; 
};

%skip

ConstantDef => VARIABLE DEF CONSTANT NL 
               INDENT Expr:e COLON SimpleType NL OUTDENT 
{ std::cout << "*** expression =\n" << e << "\n"; } 
            ;

StructDef  => DeclAttrs STRUCT Identifier DEF NL 
              INDENT SimpleFieldSeq OUTDENT OptEnd ;

SimpleFieldSeq  => SimpleFieldLine:seq NL SimpleFieldSeq:rest       { return new ast::fixedfields( std::move(seq), std::move(rest) ); } 
           | SWITCH NL OptionSeq : opt                              { return new ast::optionalfields( std::move( opt)); } 
           | SWITCH VARIABLE:var NL OptionSeq : opt                 { return new ast::optionalfields( var, std::move( opt )); }  
           |                                                        { return new ast::nofields( ); } 
           ;

SimpleFieldLine => FieldDecl:decl                                       { return std::vector< ast::fielddecl > { decl }; } 
               | SimpleFieldLine:line COMMA FieldDecl:decl              { line. push_back( std::move( decl )); return line; } 
               ;

 FieldDecl => VARIABLE:var COLON SimpleType:tp                          { return ast::fielddecl( exactname(var), tp, false ); } 
               | VARIABLE:var COLON SimpleType:tp LBRACKET RBRACKET     { return ast::fielddecl( exactname(var), tp, true ); } 
             ;

SimpleType => VARIABLE:var                                              { return new ast::ident( var ); } 
         | SimpleType:tp WITH Property:a                                { return new ast::restrict( std::move(tp), std::move(a)); } 
         ; 

OptionSeq     => OptionSeq:opt Property:a ARROW NL 
                 INDENT SimpleFieldSeq:seq OUTDENT 
                   { opt. push_back( std::pair( a, seq )); return opt; } 
               | OptionSeq:opt Property:a ARROW NL                               { opt. push_back( std::pair( a, new ast::nofields( )) ); return opt; } 
               |                                                                  { return std::vector< std::pair< ast, ast >> ( ); } 
               ;

FunctionDef => VARIABLE DEF DeclAttrs FUNCTION ARROW SimpleType NL 
               FunctionBody  
               | VARIABLE DEF DeclAttrs FUNCTION ARROW SimpleType NL
               INDENT Parameters OUTDENT FunctionBody 
               ;

FunctionBody => SCOPE OptIdentifier NL INDENT Statements OUTDENT OptEnd
             | RETURN Expr NL
             ;
 
Parameters => Parameters ParameterLine NL
              | 
              ; 

ParameterLine => Parameter 
              | ParameterLine COMMA Parameter
              ;

Parameter => VARIABLE COLON SimpleType 
          | VARIABLE COLON AND SimpleType 
          ;

ConstructorDef => VARIABLE DEF CONSTRUCTOR ARROW SimpleType NL
                  INDENT Parameter NL OUTDENT FunctionBody 
               ;
 
OptIdentifier => VARIABLE
              |
              ;


Statement         => StatementLine NL
                   | VARIABLE COLON SimpleType ASSIGN Expr NL
                   | WHILE Expr NL INDENT Statements OUTDENT
                   | FOR VARIABLE EL Expr NL INDENT Statements OUTDENT 
                   | FOR VARIABLE COLON SimpleType EL Expr NL 
                     INDENT Statements OUTDENT 
                   | IF Expr NL INDENT Statements OUTDENT OptEnd 
                   | IF Expr NL INDENT Statements OUTDENT ELSE NL 
                                INDENT Statements OUTDENT

                   | SWITCH Expr NL CaseSeq END NL
                   | SCOPE OptIdentifier NL INDENT Statements OUTDENT
                   ;

StatementLine      => SimpleStatement 
                   | StatementLine SEMICOLON SimpleStatement
                   ;

Statements         => Statement
                   | Statements Statement
                   ;

SimpleStatement    => Expr
                   | RETURN Expr
                   | RESTART OptIdentifier 
                   | EXIT OptIdentifier
                   ;

CaseSeq           => CaseSeq Property ARROW NL INDENT Statements OUTDENT
                   |
                   ;

DeclAttrs        => 
                  | sym_VISIBLE
                  | sym_HIDDEN 
                  ;


Expr => Expr : e1 ASSIGN Expr2 : e2               { return new ast::apply( new ast::fullident( ast::op_assign( )), std::move(e1), std::move(e2) ); } 
                   | Expr:e1 IADD Expr2:e2                 { return new ast::apply( new ast::fullident( ast::op_iadd( )), std::move(e1), std::move(e2) ); } 
                   | Expr:e1 ISUB Expr2:e2                 { return new ast::apply( new ast::fullident( ast::op_isub( )), std::move(e1), std::move(e2) ); } 
                   | Expr:e1 IMUL Expr2:e2                 { return new ast::apply( new ast::fullident( ast::op_imul( )), std::move(e1), std::move(e2) ); } 
                   | Expr:e1 ITRUEDIV Expr2:e2             { return new ast::apply( new ast::fullident( ast::op_itruediv( )), std::move(e1), std::move(e2) ); } 
                   | Expr:e1 IMOD Expr2:e2                 { return new ast::apply( new ast::fullident( ast::op_imod( )), std::move(e1), std::move(e2) ); } 
                   | Expr:e1 IPOW Expr2:e2                 { return new ast::apply( new ast::fullident( ast::op_ipow( )), std::move(e1), std::move(e2) ); } 
                   | Expr:e1 READ Expr2:e2                 { return new ast::apply( new ast::fullident( ast::op_read( )), std::move(e1), std::move(e2) ); }
                   | Expr:e1 WRITE Expr2:e2                { return new ast::apply( new ast::fullident( ast::op_write( )), std::move(e1), std::move(e2) ); } 
                   | Expr2:e                               { return e; } 
                   ;

Expr2        => Expr2:e1 OR OptNL Expr3:e2         { return new ast::apply( new ast::fullident( ast::op_if( )), e1, new ast::constant<bool> ( true ), e2 ); } 
                | Expr3:e                           { return e; }
                   ;

Expr3     => Expr3:e1 AND OptNL Expr4:e2      { return new ast::apply( new ast::fullident( ast::op_if( )), e1, e2, new ast::constant<bool> ( false )); } 
          | Expr4:e                                 { return e; }
          ;

Expr4         => Expr5:e1 QUESTION Expr5:e2 COLON Expr4:e3        { return new ast::apply( new ast::fullident( ast::op_if( )), e1, e2, e3 ); }  
              | Expr5:e                                           { return e; }
              ;

Expr5       => NOT Expr5: e            { return new ast::apply( new ast::fullident( ast::op_if( )), e,
                                                                new ast::constant<bool> ( false ),
                                                                new ast::constant<bool> ( true )); } 
            | Expr10 : e               { return e; }  
            ; 

%endskip

Expr10 => Expr11 : e1 EQ Expr11 : e2
   { return ast( expr_apply, { e1, e2 }, identifier( ) + "__eq__" ); }
| Expr11 : e1 NE Expr11 : e2
   { return ast( expr_apply, { e1, e2 }, identifier( ) + "__ne__" ); }
| Expr11 : e1 LT Expr11 : e2
   { return ast( expr_apply, { e1, e2 }, identifier( ) + "__lt__" ); }
| Expr11 : e1 GT Expr11 : e2  
   { return ast( expr_apply, { e1, e2 }, identifier( ) + "__gt__" ); }
| Expr11 : e1 LE Expr11 : e2
   { return ast( expr_apply, { e1, e2 }, identifier( ) + "__le__" ); }
| Expr11 : e1 GE Expr11 : e2
   { return ast( expr_apply, { e1, e2 }, identifier( ) + "__ge__" ); }
| Expr11 : e1 EL Expr11 : e2
   { return ast( expr_apply, { e1, e2 }, identifier( ) + "__el__" ); }
| Expr11 : e 
   { return e; } 
; 

Expr11 => Expr11 : e1 ADD Expr12 : e2 
   { return ast( expr_apply, { e1, e2 }, identifier( ) + "__add__" ); } 
| Expr11 : e1 SUB Expr12 : e2 
   { return ast( expr_apply, { e1, e2 }, identifier( ) + "__sub__" ); } 
| Expr12 : e
   { return e; } 
; 

Expr12 => Expr12 : e1 MUL Expr13:e2 
   { return ast( expr_apply, { e1, e2 }, identifier( ) + "__mul__" ); }
| Expr12 : e1 TRUEDIV Expr13 : e2
   { return ast( expr_apply, { e1, e2 }, identifier( ) + "__truediv__" ); }
| Expr12 : e1 MOD Expr13 : e2
   { return ast( expr_apply, { e1, e2 }, identifier( ) + "__mod( )__" ); } 
| Expr13 : e 
   { return e; } 
;

Expr13 => Expr14 : e1 POW Expr13 : e2
   { return ast( expr_apply, { e1, e2 }, identifier( ) + "__pow__" ); }
| Expr14 : e 
   { return e; } 
;

Expr14 => ADD Expr14 : e 
   { return ast( expr_apply, { e }, identifier( ) + "__pos__" ); }
| SUB Expr14 : e 
   { return ast( expr_apply, { e }, identifier( ) + "__neg__" ); }
| Expr20 : e 
   { return e; } 
;  


Expr20  => Expr21 : e PLUSPLUS  
   { return ast( expr_apply, { e }, identifier( ) + "__xpp__" ); } 
| PLUSPLUS Expr21 : e   
   { return ast( expr_apply, { e }, identifier( ) + "__ppx__" ); } 
| Expr21 : e MINUSMINUS 
   { return ast( expr_apply, { e }, identifier( ) + "__xmm__" ); } 
| MINUSMINUS Expr21 : e     
   { return ast( expr_apply, { e }, identifier( ) + "__mmx__" ); } 
| Expr21 : e 
   { return e; } 
;


Expr21     => LEN Expr21 : e 
   { return ast( expr_apply, { e }, identifier( ) + "__sz__" ); }
| Expr30 : e    
   { return e; } 
; 

%skip

Expr30       => Expr30:e LPAR RPAR                                      { return new ast::apply(e); } 
             | Expr30:e LPAR Args:args RPAR                             { return new ast::apply( std::move(e), std::move(args) ); }
             | Expr30:e LPAR NL INDENT Args:args NL OUTDENT RPAR                { return new ast::apply( std::move(e), std::move(args) ); } 
             | Expr30:e DOT VARIABLE:f                                  { return new ast::fieldindex( std::move(e), f ); }  
             | Expr30:e DOT VARIABLE:f LBRACKET Args:args RBRACKET      { return new ast::fieldindex( std::move(e), f, std::move(args) ); } 
             | Expr30:e DOT VARIABLE:f LBRACKET INDENT
               Args:args NL OUTDENT RBRACKET                                { return new ast::fieldindex( std::move(e), f, std::move(args) ); } 
             | Identifier : id                                          { return new ast::fullident( std::move( id )); } 
%endskip
Expr30 => UNITCONST          { return ast( unit_const ); } 
| BOOLCONST : val            { return ast( bool_const, val ); } 
| CHARCONST : val            { return ast( char_const, val ); }
| SELECTORCONST : val        { return ast( sel_const, val ); } 
| U64CONST: val              { return ast( u64_const, val ); } 
| INTEGERCONST : val         { return ast( integer_const, val ); } 
| DOUBLECONST : val          { return ast( double_const, val ); } 
| STRINGCONST : val          { return ast( string_const, val ); } 
%skip
             | LPAR Expr:e RPAR                                         { return e; } 
             | LBRACKET RBRACKET                                        { return new ast::apply( new ast::fullident( ast::op_tuple( )) ); } 
             | LBRACKET Args: args RBRACKET                             { return new ast::apply( new ast::fullident( ast::op_tuple( )), std::move( args )); }  
             | LBRACKET NL INDENT Args:args NL OUTDENT RBRACKET                 { return new ast::apply( new ast::fullident( ast::op_tuple( )), std::move( args )); }
%endskip
             ; 
%skip

Args         =>  Args:args COMMA OptNL Expr:e                          { args. push_back( std::move(e)); return args; } 
             |   Expr:e                                                { std::vector< ast > args; args. push_back( std::move(e)); return args; }
             ;

%endskip
