#pragma once

#include "tiki/base/types.hpp"
#include "tiki/container/fixed_array.hpp"
#include "tiki/container/fixed_sized_array.hpp"
#include "tiki/graphics/graphics_state_object.hpp"
#include "tiki/graphics/graphics_system_limits.hpp"
#include "tiki/graphics/vertex_attribute.hpp"

namespace tiki
{
	class Shader;

	struct VertexFormatParameters
	{
		const VertexAttribute*	pAttributes;
		uintsize					attributeCount;
	};

	class VertexFormat : public GraphicsStateObject
	{
		TIKI_NONCOPYABLE_WITHCTOR_CLASS( VertexFormat );
		friend class GraphicsContext;
		friend class GraphicsSystem;

	public:

		bool					isCreated() const;

		const VertexAttribute&	getAttributeByIndex( uintsize index ) const { return m_attributes[ index ]; }
		uintsize					getAttributeCount() const { return m_attributes.getCount(); }

		uintsize					getVertexStride( uintsize streamIndex ) const { return m_vertexStride[ streamIndex ]; }

	private: // friend

		void					create( const VertexFormatParameters& creationParameters );
		void					dispose();

	private:

		FixedSizedArray< VertexAttribute, GraphicsSystemLimits_MaxVertexAttributes >	m_attributes;
		FixedSizedArray< uintsize, GraphicsSystemLimits_MaxInputStreams >					m_vertexStride;
	};
}
