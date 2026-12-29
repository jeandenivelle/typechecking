
// This code was automatically built by TreeGen
// Written by Hans de Nivelle, see www.compiler-tools.eu

#include "flatterm.h"

interpreter::flatterm::flatterm( const flatterm& from )
   : _ssss( from. _ssss )
{
   // std::cout << "flatterm( const flatterm& " << from. _ssss << " )";
   
   switch( from. _ssss )
   {
   case flat_boolconst:
      tvm::init( repr. _fld00. loc, from. repr. _fld00. loc );
      break;
   case flat_charconst:
      tvm::init( repr. _fld01. loc, from. repr. _fld01. loc );
      break;
   case flat_u64const:
   case flat_debruijn:
      tvm::init( repr. _fld02. loc, from. repr. _fld02. loc );
      break;
   case flat_doubleconst:
      tvm::init( repr. _fld03. loc, from. repr. _fld03. loc );
      break;
   case flat_integer:
      tvm::init( repr. _fld04. loc, from. repr. _fld04. loc );
      break;
   case flat_selconst:
      tvm::init( repr. _fld05. loc, from. repr. _fld05. loc );
      break;
   case flat_unitconst:
   case flat_some_u64:
   case flat_some_integer:
   case flat_some_double:
   case flat_some_char:
   case flat_some_bool:
      break;
   }
}

interpreter::flatterm::flatterm( flatterm&& from ) noexcept
   : _ssss( from. _ssss )
{
   // std::cout << "flatterm( flatterm&& " << from. _ssss << " )";
   
   switch( from. _ssss )
   {
   case flat_boolconst:
      tvm::init( repr. _fld00. loc, std::move( from. repr. _fld00. loc ) );
      tvm::destroy( from. repr. _fld00. loc );
      break;
   case flat_charconst:
      tvm::init( repr. _fld01. loc, std::move( from. repr. _fld01. loc ) );
      tvm::destroy( from. repr. _fld01. loc );
      break;
   case flat_u64const:
   case flat_debruijn:
      tvm::init( repr. _fld02. loc, std::move( from. repr. _fld02. loc ) );
      tvm::destroy( from. repr. _fld02. loc );
      break;
   case flat_doubleconst:
      tvm::init( repr. _fld03. loc, std::move( from. repr. _fld03. loc ) );
      tvm::destroy( from. repr. _fld03. loc );
      break;
   case flat_integer:
      tvm::init( repr. _fld04. loc, std::move( from. repr. _fld04. loc ) );
      tvm::destroy( from. repr. _fld04. loc );
      break;
   case flat_selconst:
      tvm::init( repr. _fld05. loc, std::move( from. repr. _fld05. loc ) );
      tvm::destroy( from. repr. _fld05. loc );
      break;
   case flat_unitconst:
   case flat_some_u64:
   case flat_some_integer:
   case flat_some_double:
   case flat_some_char:
   case flat_some_bool:
      break;
   }

   // Leave from in trivial state:
   
   from. _ssss = flat_unitconst;
   new (&from. repr) options( );
}

// Note that the implementation of assignment is minimalistic.
// One should create special cases for when *this and from are 
// in the same state.

const interpreter::flatterm & interpreter::flatterm::operator = ( const flatterm& from )
{
   if( this == &from )
      return *this;
   
   switch( from. _ssss )
   {
   }

   this -> ~flatterm( );
   
   _ssss = from. _ssss;
   
   switch( _ssss )
   {
   case flat_boolconst:
      tvm::init( repr. _fld00. loc, from. repr. _fld00. loc );
      break;
   case flat_charconst:
      tvm::init( repr. _fld01. loc, from. repr. _fld01. loc );
      break;
   case flat_u64const:
   case flat_debruijn:
      tvm::init( repr. _fld02. loc, from. repr. _fld02. loc );
      break;
   case flat_doubleconst:
      tvm::init( repr. _fld03. loc, from. repr. _fld03. loc );
      break;
   case flat_integer:
      tvm::init( repr. _fld04. loc, from. repr. _fld04. loc );
      break;
   case flat_selconst:
      tvm::init( repr. _fld05. loc, from. repr. _fld05. loc );
      break;
   case flat_unitconst:
   case flat_some_u64:
   case flat_some_integer:
   case flat_some_double:
   case flat_some_char:
   case flat_some_bool:
      break;
   }

   return *this;
}

// We don't check self assignment in the moving case, because it is UB:

const interpreter::flatterm & interpreter::flatterm::operator = ( flatterm&& from ) noexcept
{
   if( _ssss == from. _ssss )
   {
      switch( _ssss )
      {
      case flat_boolconst:
         tvm::assign( repr. _fld00. loc, std::move( from. repr. _fld00. loc ) );
         tvm::destroy( from. repr. _fld00. loc );
         break;
      case flat_charconst:
         tvm::assign( repr. _fld01. loc, std::move( from. repr. _fld01. loc ) );
         tvm::destroy( from. repr. _fld01. loc );
         break;
      case flat_u64const:
      case flat_debruijn:
         tvm::assign( repr. _fld02. loc, std::move( from. repr. _fld02. loc ) );
         tvm::destroy( from. repr. _fld02. loc );
         break;
      case flat_doubleconst:
         tvm::assign( repr. _fld03. loc, std::move( from. repr. _fld03. loc ) );
         tvm::destroy( from. repr. _fld03. loc );
         break;
      case flat_integer:
         tvm::assign( repr. _fld04. loc, std::move( from. repr. _fld04. loc ) );
         tvm::destroy( from. repr. _fld04. loc );
         break;
      case flat_selconst:
         tvm::assign( repr. _fld05. loc, std::move( from. repr. _fld05. loc ) );
         tvm::destroy( from. repr. _fld05. loc );
         break;
      case flat_unitconst:
      case flat_some_u64:
      case flat_some_integer:
      case flat_some_double:
      case flat_some_char:
      case flat_some_bool:
         break;
      }

      // Leave from in trivial state:

      from. _ssss = flat_unitconst;
      new (&from. repr) options( );
      return *this;
   }
   else
   {
      // I believe that this wll be safe, because we have
      // the only reference to other: 

      this -> ~flatterm( );

      new (this) flatterm( std::move( from ));
      return *this;
   }
}

interpreter::flatterm::~flatterm( ) noexcept
{
   // If there are prefix fields, they will be destroyed automatically

   switch( _ssss )
   {
   case flat_boolconst:
      tvm::destroy( repr. _fld00. loc );
      break;
   case flat_charconst:
      tvm::destroy( repr. _fld01. loc );
      break;
   case flat_u64const:
   case flat_debruijn:
      tvm::destroy( repr. _fld02. loc );
      break;
   case flat_doubleconst:
      tvm::destroy( repr. _fld03. loc );
      break;
   case flat_integer:
      tvm::destroy( repr. _fld04. loc );
      break;
   case flat_selconst:
      tvm::destroy( repr. _fld05. loc );
      break;
   case flat_unitconst:
   case flat_some_u64:
   case flat_some_integer:
   case flat_some_double:
   case flat_some_char:
   case flat_some_bool:
      break;
   }
}

bool interpreter::flatterm::very_equal_to( const flatterm & other ) const
{
   if( _ssss != other. _ssss )
      return false;

   switch( _ssss )
   {
   case flat_boolconst:
      if( tvm::distinct( repr. _fld00. loc, other. repr. _fld00. loc ))
         return false;
      return true;
   case flat_charconst:
      if( tvm::distinct( repr. _fld01. loc, other. repr. _fld01. loc ))
         return false;
      return true;
   case flat_u64const:
   case flat_debruijn:
      if( tvm::distinct( repr. _fld02. loc, other. repr. _fld02. loc ))
         return false;
      return true;
   case flat_doubleconst:
      if( tvm::distinct( repr. _fld03. loc, other. repr. _fld03. loc ))
         return false;
      return true;
   case flat_integer:
      if( tvm::distinct( repr. _fld04. loc, other. repr. _fld04. loc ))
         return false;
      return true;
   case flat_selconst:
      if( tvm::distinct( repr. _fld05. loc, other. repr. _fld05. loc ))
         return false;
      return true;
   case flat_unitconst:
   case flat_some_u64:
   case flat_some_integer:
   case flat_some_double:
   case flat_some_char:
   case flat_some_bool:
      return true;
   }
}

void interpreter::flatterm::printstate( std::ostream& out ) const
{
   switch( _ssss )
   {
   }
}

