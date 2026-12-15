
#include "location.h"

std::ostream& parsing::operator << ( std::ostream& out, fileposition pos )
{
   out << pos. line << "/" << pos. col;
   return out;
}

int parsing::compare( fileposition pos1, fileposition pos2 ) 
{
   if( pos1. line > pos2. line ) return 1;
   if( pos1. line < pos2. line ) return -1;

   if( pos1. col > pos2. col ) return 1;
   if( pos1. col < pos2. col ) return -1;

   return 0;
}

void parsing::location::merge( const location& loc )
{
   if( pos1 > loc.pos1 || pos2 > loc.pos2 )
      throw std::logic_error( "location::merge, second location before first" );

   pos2 = loc.pos2;
}

std::ostream& parsing::operator << ( std::ostream& out, 
                                     const parsing::location& loc ) 
{
   out << loc. filename; 
   out << "[ " << loc.pos1 << " ... " << loc.pos2 << " ]"; 
   return out;
}


