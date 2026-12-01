#pragma once

#include "tiki/tool_generic_data/generic_data_type.hpp"

#include "tiki/container/list.hpp"
#include "tiki/tool_generic_data/generic_data_value.hpp"

namespace tiki
{
	struct GenericDataStructField
	{
		DynamicString			name;
		const GenericDataType*	pType;
		GenericDataTypeMode		mode;
		bool					isInherited;
	};

	class GenericDataTypeStruct : public GenericDataType
	{
		TIKI_NONCOPYABLE_CLASS( GenericDataTypeStruct );

	public:

		typedef ArrayView< GenericDataStructField > FieldArrayView;

												GenericDataTypeStruct( GenericDataTypeCollection& collection, const DynamicString& name, const DynamicString& filename, GenericDataTypeMode mode, const GenericDataTypeStruct* pBaseType );
		virtual									~GenericDataTypeStruct();

		virtual bool							loadFromXml( XmlElement* pTypeNode ) override;
		virtual bool							exportCode( GenericDataExportData& targetData, GenericDataTypeMode mode ) const override;

		virtual uintsize							getAlignment() const override;
		virtual uintsize							getSize() const override;
		virtual DynamicString					getCodeExportName() const override;
		virtual crc32							getTypeCrc() const override;

		const GenericDataTypeStruct*			getBaseType() const;
		bool									isDerivedType( const GenericDataTypeStruct* pType ) const;

		//void									addField( const DynamicString& name, const GenericDataType* pType, GenericDataTypeMode mode = GenericDataTypeMode_ToolAndRuntime );
		//void									removeField( const DynamicString& name );

		const List< GenericDataStructField >&	getFields() const;
		uintsize									getFieldCount() const { return m_fields.getCount(); }
		const GenericDataStructField*			getFieldByName( const DynamicString& name ) const;
		uintsize									getFieldIndexByName( const DynamicString& name ) const;

		FieldArrayView							getLocalFields() const;
		uintsize									getLocalFieldOffset() const { return m_localFieldOffset; }

		const GenericDataObject*				getDefaultObject() const { return m_pDefaultObject; }

	private:

		const GenericDataTypeStruct*			m_pBaseType;

		GenericDataObject*						m_pDefaultObject;

		uintsize									m_alignment;
		uintsize									m_size;

		List< GenericDataStructField >			m_fields;
		uintsize									m_localFieldOffset;
	};
}
