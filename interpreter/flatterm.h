
// This code was automatically built by TreeGen
// Written by Hans de Nivelle, see www.compiler-tools.eu

#ifndef INTERPRETER_FLATTERM_
#define INTERPRETER_FLATTERM_

#include <iostream>
#include <utility>
#include <tuple>
#include <initializer_list>
#include "selector.h"


#line 26 "interpreter/treedefs.rec"
#include "tvm/includes.h"
   #include "usel.h" 
   #include "util/bigint.h"


namespace interpreter { 


   class flatterm
   {
   private:
      selector _ssss;

      using _loc00 = bool;
      using _scal00 = tvm::unit;
      using _rep00 = tvm::unit;
      using _loc01 = char;
      using _scal01 = tvm::unit;
      using _rep01 = tvm::unit;
      using _loc02 = size_t;
      using _scal02 = tvm::unit;
      using _rep02 = tvm::unit;
      using _loc03 = double;
      using _scal03 = tvm::unit;
      using _rep03 = tvm::unit;
      using _loc04 = bigint;
      using _scal04 = tvm::unit;
      using _rep04 = tvm::unit;
      using _loc05 = usel;
      using _scal05 = tvm::unit;
      using _rep05 = tvm::unit;
      using _loc06 = tvm::unit;
      using _scal06 = tvm::unit;
      using _rep06 = tvm::unit;

      static constexpr bool check = true;

      union options
      {
         tvm::field< _loc00, _scal00, _rep00 > _fld00;
         tvm::field< _loc01, _scal01, _rep01 > _fld01;
         tvm::field< _loc02, _scal02, _rep02 > _fld02;
         tvm::field< _loc03, _scal03, _rep03 > _fld03;
         tvm::field< _loc04, _scal04, _rep04 > _fld04;
         tvm::field< _loc05, _scal05, _rep05 > _fld05;
         tvm::field< _loc06, _scal06, _rep06 > _fld06;

         options( ) : _fld06( ) { }
         ~options( ) noexcept { }
      };

   private:
      options repr;

   public:
      flatterm( ) = delete;
      flatterm( const flatterm& );
      flatterm( flatterm&& ) noexcept;
      const flatterm& operator = ( const flatterm& );
      const flatterm& operator = ( flatterm&& ) noexcept;
      ~flatterm( ) noexcept;
      
      selector sel( ) const { return _ssss; }
      bool very_equal_to( const flatterm& ) const;
      void printstate( std::ostream& out ) const;
      
      flatterm( selector sel, const bool & _xx00 )
         : _ssss( sel )
      {
         if constexpr( check )
         {
            switch( _ssss )
            {
            case flat_boolconst:
               break;
            default:
               throw std::invalid_argument( "wrong selector for constructor" );
            }
         }
         tvm::init( repr. _fld00. loc, _xx00 );
      }

      flatterm( selector sel, const char & _xx00 )
         : _ssss( sel )
      {
         if constexpr( check )
         {
            switch( _ssss )
            {
            case flat_charconst:
               break;
            default:
               throw std::invalid_argument( "wrong selector for constructor" );
            }
         }
         tvm::init( repr. _fld01. loc, _xx00 );
      }

      flatterm( selector sel, const size_t & _xx00 )
         : _ssss( sel )
      {
         if constexpr( check )
         {
            switch( _ssss )
            {
            case flat_u64const:
            case flat_debruijn:
               break;
            default:
               throw std::invalid_argument( "wrong selector for constructor" );
            }
         }
         tvm::init( repr. _fld02. loc, _xx00 );
      }

      flatterm( selector sel, const double & _xx00 )
         : _ssss( sel )
      {
         if constexpr( check )
         {
            switch( _ssss )
            {
            case flat_doubleconst:
               break;
            default:
               throw std::invalid_argument( "wrong selector for constructor" );
            }
         }
         tvm::init( repr. _fld03. loc, _xx00 );
      }

      flatterm( selector sel, const bigint & _xx00 )
         : _ssss( sel )
      {
         if constexpr( check )
         {
            switch( _ssss )
            {
            case flat_integer:
               break;
            default:
               throw std::invalid_argument( "wrong selector for constructor" );
            }
         }
         tvm::init( repr. _fld04. loc, _xx00 );
      }

      flatterm( selector sel, const usel & _xx00 )
         : _ssss( sel )
      {
         if constexpr( check )
         {
            switch( _ssss )
            {
            case flat_selconst:
               break;
            default:
               throw std::invalid_argument( "wrong selector for constructor" );
            }
         }
         tvm::init( repr. _fld05. loc, _xx00 );
      }

      flatterm( selector sel )
         : _ssss( sel )
      {
         if constexpr( check )
         {
            switch( _ssss )
            {
            case flat_unitconst:
            case flat_some_u64:
            case flat_some_integer:
            case flat_some_double:
            case flat_some_char:
            case flat_some_bool:
               break;
            default:
               throw std::invalid_argument( "wrong selector for constructor" );
            }
         }
      }

      bool option_is_boolconst( ) const noexcept
      {
         switch( _ssss )
         {
         case flat_boolconst:
            return true;
         default:
            return false;
         }
      }

      struct const_boolconst
      {
         const flatterm* _xxxx;
         const flatterm & operator * ( ) const { return * _xxxx; }
         const_boolconst( const flatterm* _xxxx ) : _xxxx( _xxxx ) { }

         const bool & val( ) const { return _xxxx -> repr. _fld00. loc; }
      };

      const_boolconst view_boolconst( ) const
      {
         if constexpr( check )
         {
            if( !option_is_boolconst( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }

      struct mut_boolconst
      {
         flatterm* _xxxx;
         mut_boolconst( flatterm* _xxxx ) : _xxxx( _xxxx ) { }
         const flatterm & operator * ( ) const { return * _xxxx; }

         bool & val( ) const { return _xxxx -> repr. _fld00. loc; }
         bool extr_val( ) const { return std::move( _xxxx -> repr. _fld00. loc ); }
         void update_val( const bool & from ) const { _xxxx -> repr. _fld00. loc = from; }
      };

      mut_boolconst view_boolconst( )
      {
         if constexpr( check )
         {
            if( !option_is_boolconst( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }
      
      bool option_is_charconst( ) const noexcept
      {
         switch( _ssss )
         {
         case flat_charconst:
            return true;
         default:
            return false;
         }
      }

      struct const_charconst
      {
         const flatterm* _xxxx;
         const flatterm & operator * ( ) const { return * _xxxx; }
         const_charconst( const flatterm* _xxxx ) : _xxxx( _xxxx ) { }

         const char & val( ) const { return _xxxx -> repr. _fld01. loc; }
      };

      const_charconst view_charconst( ) const
      {
         if constexpr( check )
         {
            if( !option_is_charconst( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }

      struct mut_charconst
      {
         flatterm* _xxxx;
         mut_charconst( flatterm* _xxxx ) : _xxxx( _xxxx ) { }
         const flatterm & operator * ( ) const { return * _xxxx; }

         char & val( ) const { return _xxxx -> repr. _fld01. loc; }
         char extr_val( ) const { return std::move( _xxxx -> repr. _fld01. loc ); }
         void update_val( const char & from ) const { _xxxx -> repr. _fld01. loc = from; }
      };

      mut_charconst view_charconst( )
      {
         if constexpr( check )
         {
            if( !option_is_charconst( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }
      
      bool option_is_debruijn( ) const noexcept
      {
         switch( _ssss )
         {
         case flat_debruijn:
            return true;
         default:
            return false;
         }
      }

      struct const_debruijn
      {
         const flatterm* _xxxx;
         const flatterm & operator * ( ) const { return * _xxxx; }
         const_debruijn( const flatterm* _xxxx ) : _xxxx( _xxxx ) { }

         const size_t & index( ) const { return _xxxx -> repr. _fld02. loc; }
      };

      const_debruijn view_debruijn( ) const
      {
         if constexpr( check )
         {
            if( !option_is_debruijn( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }

      struct mut_debruijn
      {
         flatterm* _xxxx;
         mut_debruijn( flatterm* _xxxx ) : _xxxx( _xxxx ) { }
         const flatterm & operator * ( ) const { return * _xxxx; }

         size_t & index( ) const { return _xxxx -> repr. _fld02. loc; }
         size_t extr_index( ) const { return std::move( _xxxx -> repr. _fld02. loc ); }
         void update_index( const size_t & from ) const { _xxxx -> repr. _fld02. loc = from; }
      };

      mut_debruijn view_debruijn( )
      {
         if constexpr( check )
         {
            if( !option_is_debruijn( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }
      
      bool option_is_doubleconst( ) const noexcept
      {
         switch( _ssss )
         {
         case flat_doubleconst:
            return true;
         default:
            return false;
         }
      }

      struct const_doubleconst
      {
         const flatterm* _xxxx;
         const flatterm & operator * ( ) const { return * _xxxx; }
         const_doubleconst( const flatterm* _xxxx ) : _xxxx( _xxxx ) { }

         const double & val( ) const { return _xxxx -> repr. _fld03. loc; }
      };

      const_doubleconst view_doubleconst( ) const
      {
         if constexpr( check )
         {
            if( !option_is_doubleconst( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }

      struct mut_doubleconst
      {
         flatterm* _xxxx;
         mut_doubleconst( flatterm* _xxxx ) : _xxxx( _xxxx ) { }
         const flatterm & operator * ( ) const { return * _xxxx; }

         double & val( ) const { return _xxxx -> repr. _fld03. loc; }
         double extr_val( ) const { return std::move( _xxxx -> repr. _fld03. loc ); }
         void update_val( const double & from ) const { _xxxx -> repr. _fld03. loc = from; }
      };

      mut_doubleconst view_doubleconst( )
      {
         if constexpr( check )
         {
            if( !option_is_doubleconst( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }
      
      bool option_is_integerconst( ) const noexcept
      {
         switch( _ssss )
         {
         case flat_integer:
            return true;
         default:
            return false;
         }
      }

      struct const_integerconst
      {
         const flatterm* _xxxx;
         const flatterm & operator * ( ) const { return * _xxxx; }
         const_integerconst( const flatterm* _xxxx ) : _xxxx( _xxxx ) { }

         const bigint & val( ) const { return _xxxx -> repr. _fld04. loc; }
      };

      const_integerconst view_integerconst( ) const
      {
         if constexpr( check )
         {
            if( !option_is_integerconst( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }

      struct mut_integerconst
      {
         flatterm* _xxxx;
         mut_integerconst( flatterm* _xxxx ) : _xxxx( _xxxx ) { }
         const flatterm & operator * ( ) const { return * _xxxx; }

         bigint & val( ) const { return _xxxx -> repr. _fld04. loc; }
         bigint extr_val( ) const { return std::move( _xxxx -> repr. _fld04. loc ); }
         void update_val( const bigint & from ) const { _xxxx -> repr. _fld04. loc = from; }
      };

      mut_integerconst view_integerconst( )
      {
         if constexpr( check )
         {
            if( !option_is_integerconst( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }
      
      bool option_is_selconst( ) const noexcept
      {
         switch( _ssss )
         {
         case flat_selconst:
            return true;
         default:
            return false;
         }
      }

      struct const_selconst
      {
         const flatterm* _xxxx;
         const flatterm & operator * ( ) const { return * _xxxx; }
         const_selconst( const flatterm* _xxxx ) : _xxxx( _xxxx ) { }

         const usel & val( ) const { return _xxxx -> repr. _fld05. loc; }
      };

      const_selconst view_selconst( ) const
      {
         if constexpr( check )
         {
            if( !option_is_selconst( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }

      struct mut_selconst
      {
         flatterm* _xxxx;
         mut_selconst( flatterm* _xxxx ) : _xxxx( _xxxx ) { }
         const flatterm & operator * ( ) const { return * _xxxx; }

         usel & val( ) const { return _xxxx -> repr. _fld05. loc; }
         usel extr_val( ) const { return std::move( _xxxx -> repr. _fld05. loc ); }
         void update_val( const usel & from ) const { _xxxx -> repr. _fld05. loc = from; }
      };

      mut_selconst view_selconst( )
      {
         if constexpr( check )
         {
            if( !option_is_selconst( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }
      
      bool option_is_some_bool( ) const noexcept
      {
         switch( _ssss )
         {
         case flat_some_bool:
            return true;
         default:
            return false;
         }
      }

      struct const_some_bool
      {
         const flatterm* _xxxx;
         const flatterm & operator * ( ) const { return * _xxxx; }
         const_some_bool( const flatterm* _xxxx ) : _xxxx( _xxxx ) { }
      };

      const_some_bool view_some_bool( ) const
      {
         if constexpr( check )
         {
            if( !option_is_some_bool( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }

      struct mut_some_bool
      {
         flatterm* _xxxx;
         mut_some_bool( flatterm* _xxxx ) : _xxxx( _xxxx ) { }
         const flatterm & operator * ( ) const { return * _xxxx; }
      };

      mut_some_bool view_some_bool( )
      {
         if constexpr( check )
         {
            if( !option_is_some_bool( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }
      
      bool option_is_some_char( ) const noexcept
      {
         switch( _ssss )
         {
         case flat_some_char:
            return true;
         default:
            return false;
         }
      }

      struct const_some_char
      {
         const flatterm* _xxxx;
         const flatterm & operator * ( ) const { return * _xxxx; }
         const_some_char( const flatterm* _xxxx ) : _xxxx( _xxxx ) { }
      };

      const_some_char view_some_char( ) const
      {
         if constexpr( check )
         {
            if( !option_is_some_char( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }

      struct mut_some_char
      {
         flatterm* _xxxx;
         mut_some_char( flatterm* _xxxx ) : _xxxx( _xxxx ) { }
         const flatterm & operator * ( ) const { return * _xxxx; }
      };

      mut_some_char view_some_char( )
      {
         if constexpr( check )
         {
            if( !option_is_some_char( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }
      
      bool option_is_some_double( ) const noexcept
      {
         switch( _ssss )
         {
         case flat_some_double:
            return true;
         default:
            return false;
         }
      }

      struct const_some_double
      {
         const flatterm* _xxxx;
         const flatterm & operator * ( ) const { return * _xxxx; }
         const_some_double( const flatterm* _xxxx ) : _xxxx( _xxxx ) { }
      };

      const_some_double view_some_double( ) const
      {
         if constexpr( check )
         {
            if( !option_is_some_double( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }

      struct mut_some_double
      {
         flatterm* _xxxx;
         mut_some_double( flatterm* _xxxx ) : _xxxx( _xxxx ) { }
         const flatterm & operator * ( ) const { return * _xxxx; }
      };

      mut_some_double view_some_double( )
      {
         if constexpr( check )
         {
            if( !option_is_some_double( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }
      
      bool option_is_some_integer( ) const noexcept
      {
         switch( _ssss )
         {
         case flat_some_integer:
            return true;
         default:
            return false;
         }
      }

      struct const_some_integer
      {
         const flatterm* _xxxx;
         const flatterm & operator * ( ) const { return * _xxxx; }
         const_some_integer( const flatterm* _xxxx ) : _xxxx( _xxxx ) { }
      };

      const_some_integer view_some_integer( ) const
      {
         if constexpr( check )
         {
            if( !option_is_some_integer( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }

      struct mut_some_integer
      {
         flatterm* _xxxx;
         mut_some_integer( flatterm* _xxxx ) : _xxxx( _xxxx ) { }
         const flatterm & operator * ( ) const { return * _xxxx; }
      };

      mut_some_integer view_some_integer( )
      {
         if constexpr( check )
         {
            if( !option_is_some_integer( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }
      
      bool option_is_some_u64( ) const noexcept
      {
         switch( _ssss )
         {
         case flat_some_u64:
            return true;
         default:
            return false;
         }
      }

      struct const_some_u64
      {
         const flatterm* _xxxx;
         const flatterm & operator * ( ) const { return * _xxxx; }
         const_some_u64( const flatterm* _xxxx ) : _xxxx( _xxxx ) { }
      };

      const_some_u64 view_some_u64( ) const
      {
         if constexpr( check )
         {
            if( !option_is_some_u64( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }

      struct mut_some_u64
      {
         flatterm* _xxxx;
         mut_some_u64( flatterm* _xxxx ) : _xxxx( _xxxx ) { }
         const flatterm & operator * ( ) const { return * _xxxx; }
      };

      mut_some_u64 view_some_u64( )
      {
         if constexpr( check )
         {
            if( !option_is_some_u64( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }
      
      bool option_is_u64const( ) const noexcept
      {
         switch( _ssss )
         {
         case flat_u64const:
            return true;
         default:
            return false;
         }
      }

      struct const_u64const
      {
         const flatterm* _xxxx;
         const flatterm & operator * ( ) const { return * _xxxx; }
         const_u64const( const flatterm* _xxxx ) : _xxxx( _xxxx ) { }

         const size_t & val( ) const { return _xxxx -> repr. _fld02. loc; }
      };

      const_u64const view_u64const( ) const
      {
         if constexpr( check )
         {
            if( !option_is_u64const( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }

      struct mut_u64const
      {
         flatterm* _xxxx;
         mut_u64const( flatterm* _xxxx ) : _xxxx( _xxxx ) { }
         const flatterm & operator * ( ) const { return * _xxxx; }

         size_t & val( ) const { return _xxxx -> repr. _fld02. loc; }
         size_t extr_val( ) const { return std::move( _xxxx -> repr. _fld02. loc ); }
         void update_val( const size_t & from ) const { _xxxx -> repr. _fld02. loc = from; }
      };

      mut_u64const view_u64const( )
      {
         if constexpr( check )
         {
            if( !option_is_u64const( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }
      
      bool option_is_unitconst( ) const noexcept
      {
         switch( _ssss )
         {
         case flat_unitconst:
            return true;
         default:
            return false;
         }
      }

      struct const_unitconst
      {
         const flatterm* _xxxx;
         const flatterm & operator * ( ) const { return * _xxxx; }
         const_unitconst( const flatterm* _xxxx ) : _xxxx( _xxxx ) { }
      };

      const_unitconst view_unitconst( ) const
      {
         if constexpr( check )
         {
            if( !option_is_unitconst( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }

      struct mut_unitconst
      {
         flatterm* _xxxx;
         mut_unitconst( flatterm* _xxxx ) : _xxxx( _xxxx ) { }
         const flatterm & operator * ( ) const { return * _xxxx; }
      };

      mut_unitconst view_unitconst( )
      {
         if constexpr( check )
         {
            if( !option_is_unitconst( ))
               throw std::invalid_argument( "wrong selector for view" );
         }
         return this;
      }
      


#line 32 "interpreter/treedefs.rec"
void print( std::ostream& out ) const;

   };
}

#endif

