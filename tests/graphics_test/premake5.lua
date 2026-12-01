-- tests/graphics_test

dofile( "../../tiki_engine.lua" );

local project = Project:new( ProjectTypes.WindowApplication )

project:add_files( "premake5.lua" );

project:add_files( "source/*.*" );

project:add_dependency( "config" );
project:add_dependency( "core/base" );
project:add_dependency( "runtime/graphics" );
project:add_dependency( "runtime/window" );

finalize_default_solution( project )
