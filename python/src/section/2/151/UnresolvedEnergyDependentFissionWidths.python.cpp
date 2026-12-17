// system includes
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

// local includes
#include "ENDFtk/section/2/151.hpp"
#include "definitions.hpp"
#include "tools/views/views-python.hpp"

// namespace aliases
namespace python = pybind11;

namespace mf2 {

void wrapUnresolvedEnergyDependentFissionWidths( python::module& module, python::module& viewmodule ) {

  // type aliases
  using Section = njoy::ENDFtk::section::Type< 2, 151 >;
  using Component = Section::UnresolvedEnergyDependentFissionWidths;
  using LValue = Section::UnresolvedEnergyDependentFissionWidths::LValue;
  using LValueRange = RandomAccessAnyView< LValue >;

  // wrap views created by this section
  // none of these are supposed to be created directly by the user
  wrapRandomAccessAnyViewOf< LValue >(
      viewmodule,
      "any_view< UnresolvedEnergyDependentFissionWidthsLValueRange, random_access >" );

  // create the component
  python::class_< Component > component(

    module,
    "UnresolvedEnergyDependentFissionWidths",
    "MF2 MT151 section - unresolved resonance parameters with energy\n"
    "                    dependent fission widths"
  );

  // wrap the section
  component
  .def(

    python::init< double, double, int, std::vector< double >&&,
                  std::vector< LValue >&& >(),
    python::arg( "spin" ), python::arg( "ap" ), python::arg( "lssf" ),
    python::arg( "energies" ), python::arg( "lvalues" ),
    "Initialise the component\n\n"
    "Arguments:\n"
    "    self        the component\n"
    "    spin        the target spin\n"
    "    ap          the scattering radius\n"
    "    lssf        the cross section interpretation flag\n"
    "    energies    the energy values for which fission widths are given\n"
    "    lvalues     l values and the resonance parameters"
  )
  .def_property_readonly(

    "LRU",
    [] ( const Component& self ) { return self.LRU(); },
    "The resonance type (resolved or unresolved)"
  )
  .def_property_readonly(

    "type",
    [] ( const Component& self ) { return self.type(); },
    "The resonance type (resolved or unresolved)"
  )
  .def_property_readonly(

    "LRF",
    [] ( const Component& self ) { return self.LRF(); },
    "The resonance representation"
  )
  .def_property_readonly(

    "representation",
    [] ( const Component& self ) { return self.representation(); },
    "The resonance representation"
  )
  .def_property_readonly(

    "LFW",
    [] ( const Component& self ) { return self.LFW(); },
    "The average fission flag"
  )
  .def_property_readonly(

    "average_fission_width_flag",
    [] ( const Component& self ) { return self.averageFissionWidthFlag(); },
    "The average fission flag"
  )
  .def_property_readonly(

    "SPI",
    [] ( const Component& self ) { return self.SPI(); },
    "The target spin"
  )
  .def_property_readonly(

    "spin",
    [] ( const Component& self ) { return self.spin(); },
    "The target spin"
  )
  .def_property_readonly(

    "AP",
    [] ( const Component& self ) { return self.AP(); },
    "The scattering radius"
  )
  .def_property_readonly(

    "scattering_radius",
    [] ( const Component& self ) { return self.scatteringRadius(); },
    "The scattering radius"
  )
  .def_property_readonly(

    "LSSF",
    [] ( const Component& self ) { return self.LSSF(); },
    "The cross section interpretation flag"
  )
  .def_property_readonly(

    "cross_section_interpretation_flag",
    [] ( const Component& self ) { return self.crossSectionInterpretationFlag(); },
    "The cross section interpretation flag (the LSSF flag)"
  )
  .def_property_readonly(

    "NLS",
    [] ( const Component& self ) { return self.NLS(); },
    "The number of l values for which resonance parameters are given"
  )
  .def_property_readonly(

    "NE",
    &Component::NE,
    "The number of average fission width points"
  )
  .def_property_readonly(

    "ES",
    [] ( const Component& self ) -> DoubleRange
       { return self.ES(); },
    "The energy values"
  )
  .def_property_readonly(

    "energies",
    [] ( const Component& self ) -> DoubleRange
       { return self.energies(); },
    "The energy values"
  )
  .def_property_readonly(

    "number_l_values",
    [] ( const Component& self ) { return self.numberLValues(); },
    "The number of l values for which resonance parameters are given"
  )
  .def_property_readonly(

    "l_values",
    [] ( const Component& self ) -> LValueRange
       { return self.lValues(); },
    "The l values and its resonance parameters"
  );

  // add standard component definitions
  addStandardComponentDefinitions< Component >( component );
}

} // namespace mf2
