
--dofile( path.join( path.getdirectory( _SCRIPT ), "engine/buildtools/tiki_build/tiki_build.lua" ) )

tiki.project_path = path.getabsolute( path.getdirectory( _SCRIPT ) )

add_module_include_path( "modules" )
add_module_include_path( "submodules" )
