
#ifndef PARSING_ERROR_ 
#define PARSING_ERROR_  1

#include "location.h"
#include <sstream>

namespace parsing
{

   // The idea is that you declare
   // error::stream prob;
   // prob << "things are not going well today";
   // and construct error( loc, prob ); 
   
   struct error
   {
      location loc; 
      std::string reason; 

      using stream = std::ostringstream;

      error( const location& loc, const std::string& reason )
         : loc( loc ),
           reason( reason )
      { } 
      
      error( const location& loc, stream& reason )
         : loc( loc ),
           reason( reason. str( ))
      { }

   };

   inline std::ostream& operator << ( std::ostream& out, const error& err )
   {
      out << err. loc << " : " << err. reason; 
      return out; 
   }

}

#endif

