
#ifndef INTERPRETER_FIELDDEF_
#define INTERPRETER_FIELDDEF_

#include "valorref.h"
#include "property.h"

namespace interpreter
{

   enum fieldcategory { fld_scalar, fld_repeated };

   const char* getcstring( fieldcategory );

   inline std::ostream& operator << ( std::ostream& out, fieldcategory cat )
      { out << getcstring( cat ); return out; }


   struct fielddef
   {
      fieldcategory cat;  
      property precond; 
      size_t index; 
 
      fielddef( fieldcategory cat, const property& precond, size_t index )
         : cat( cat ), precond( precond ), index( index ) 
      { }
  
      void print( std::ostream& out ) const;

   };

}

#endif
 
