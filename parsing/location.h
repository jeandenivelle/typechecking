
// A location is an interval in a file. Since we have no
// file inclusion mechanism, we assume that the beginning
// and the end of the interval are in the same file. 

// We use a shared data structures for file names, in order to 
// avoid that it gets copied around many times. 

#ifndef PARSING_LOCATION_
#define PARSING_LOCATION_  

#include <iostream>
#include <string>

#include "util/normalized.h"

namespace parsing
{

   struct fileposition
   {
      uint64_t line;
      uint64_t col;

      // Like good computer scientists, we will always start 
      // counting at 0, won't we? 

      fileposition( uint64_t line, uint64_t col )
         : line( line ), col( col )
      { }

   };

   int compare( fileposition pos1, fileposition pos2 );

   inline bool operator == ( fileposition pos1, fileposition pos2 )
      { return compare( pos1, pos2 ) == 0; } 
   inline bool operator != ( fileposition pos1, fileposition pos2 )
      { return compare( pos1, pos2 ) != 0; }

   inline bool operator <= ( fileposition pos1, fileposition pos2 )
      { return compare( pos1, pos2 ) < 1; } 
   inline bool operator > ( fileposition pos1, fileposition pos2 )
      { return compare( pos1, pos2 ) == 1; } 

   inline bool operator < ( fileposition pos1, fileposition pos2 )
      { return compare( pos1, pos2 ) == -1; }
   inline bool operator >= ( fileposition pos1, fileposition pos2 )
      { return compare( pos1, pos2 ) > -1; }

   std::ostream& operator << ( std::ostream& out, fileposition pos );


   struct location 
   {
      util::normalized< std::string > filename; 

      fileposition pos1; 
      fileposition pos2;

      location( const std::string& filename, 
                const fileposition& pos1, const fileposition& pos2 )
         : filename( filename ),
           pos1( pos1 ), pos2( pos2 ) 
      { }

      location( const fileposition& pos1, const fileposition& pos2 ) 
         : filename( "std::cin" ),
           pos1( pos1 ), pos2( pos2 ) 
      { }

      location( const std::string& filename, const fileposition& pos )
         : location( filename, pos, pos )
      { }

      void merge( const location& loc );
         // Make the end of loc our end. 
         // Throws an exception if loc comes before *this. 

   };

   std::ostream& operator << ( std::ostream& , const location& );

}

#endif


