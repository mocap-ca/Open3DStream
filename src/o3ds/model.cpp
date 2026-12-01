/*
Open 3D Stream

Copyright 2020 Alastair Macleod

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
of the Software, and to permit persons to whom the Software is furnished to do
so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
#include "math.h"
#include "model.h"
#include "getTime.h"
#include "CRC.h"
#include <limits>
#include <algorithm>
#include <iterator>
#include <sstream>
#include <iostream>

//////////////////////////////////
// Operators

void operator >>(const O3DS::TransformTranslation& src, O3DS::Data::Translation &dst)
{
	dst = O3DS::Data::Translation(
		(float)src.value.x(),
		(float)src.value.y(),
		(float)src.value.z());
}

void operator >>(const O3DS::Data::Translation& src, O3DS::TransformTranslation &dst)
{
	dst = O3DS::TransformTranslation(src.x(), src.y(), src.z());
}

void operator >>(const O3DS::Data::TranslationUpdate& src, O3DS::TransformTranslation &dst)
{
	dst = O3DS::TransformTranslation(src.x(), src.y(), src.z());
}

void operator >>(const O3DS::TransformRotation& src, O3DS::Data::Rotation &dst)
{
	dst = O3DS::Data::Rotation(
		(float)src.value.x(),
		(float)src.value.y(),
		(float)src.value.z(),
		(float)src.value.w());
}

void operator >>(const O3DS::Data::Rotation& src, O3DS::TransformRotation &dst)
{
	dst = O3DS::TransformRotation(src.x(), src.y(), src.z(), src.w());
}

void operator >>(const O3DS::Data::RotationUpdate& src, O3DS::TransformRotation &dst)
{
	dst = O3DS::TransformRotation(src.x(), src.y(), src.z(), src.w());
}


void operator >>(const O3DS::TransformScale& src, O3DS::Data::Scale &dst)
{
	dst = O3DS::Data::Scale(
		(float)src.value.x(),
		(float)src.value.y(),
		(float)src.value.z());
}

void operator >>(const O3DS::Data::Scale& src, O3DS::TransformScale &dst)
{
	dst = O3DS::TransformScale(src.x(), src.y(), src.z());
}

void operator >>(const O3DS::Data::ScaleUpdate& src, O3DS::TransformScale &dst)
{
	dst = O3DS::TransformScale(src.x(), src.y(), src.z());
}

void operator >>(const O3DS::TransformMatrix& src, O3DS::Data::Matrix &dst)
{
	dst = O3DS::Data::Matrix(
		static_cast<float>(src.value(0, 0)),
		static_cast<float>(src.value(0, 1)),
		static_cast<float>(src.value(0, 2)),
		static_cast<float>(src.value(0, 3)),

		static_cast<float>(src.value(1, 0)),
		static_cast<float>(src.value(1, 1)),
		static_cast<float>(src.value(1, 2)),
		static_cast<float>(src.value(1, 3)),

		static_cast<float>(src.value(2, 0)),
		static_cast<float>(src.value(2, 1)),
		static_cast<float>(src.value(2, 2)),
		static_cast<float>(src.value(2, 3)),

		static_cast<float>(src.value(3, 0)),
		static_cast<float>(src.value(3, 1)),
		static_cast<float>(src.value(3, 2)),
		static_cast<float>(src.value(3, 3))
	);
}

void operator>>(const O3DS::Data::Matrix& src,
	O3DS::TransformMatrix& dst)
{
	dst.value <<
		src.m00(), src.m01(), src.m02(), src.m03(),
		src.m10(), src.m11(), src.m12(), src.m13(),
		src.m20(), src.m21(), src.m22(), src.m23(),
		src.m30(), src.m31(), src.m32(), src.m33();
}


O3DS::Data::Direction dir(enum O3DS::Direction d)
{
	switch (d)
	{
	case O3DS::Direction::Up: return O3DS::Data::Direction_Up;
	case O3DS::Direction::Down: return O3DS::Data::Direction_Down;
	case O3DS::Direction::Left: return O3DS::Data::Direction_Left;
	case O3DS::Direction::Right: return O3DS::Data::Direction_Right;
	case O3DS::Direction::Forward: return O3DS::Data::Direction_Forward;
	case O3DS::Direction::Back: return O3DS::Data::Direction_Back;
	}
	return O3DS::Data::Direction_Unknown;
}

enum O3DS::Direction dir(O3DS::Data::Direction d)
{
	switch (d)
	{
	case O3DS::Data::Direction_Up: return O3DS::Direction::Up;
	case O3DS::Data::Direction_Down: return O3DS::Direction::Down;
	case O3DS::Data::Direction_Left: return O3DS::Direction::Left;
	case O3DS::Data::Direction_Right: return O3DS::Direction::Right;
	case O3DS::Data::Direction_Forward: return O3DS::Direction::Forward;
	case O3DS::Data::Direction_Back: return O3DS::Direction::Back;
	}
	return O3DS::Direction::Unknown;
}

O3DS::Data::DistanceUnit distUnit(enum O3DS::DistanceUnit d)
{
	switch (d)
	{
	case O3DS::DistanceUnit::Millimeter: return O3DS::Data::DistanceUnit_Millimeter;
	case O3DS::DistanceUnit::Centimeter: return O3DS::Data::DistanceUnit_Centimeter;
	case O3DS::DistanceUnit::Meter: return O3DS::Data::DistanceUnit_Meter;
	case O3DS::DistanceUnit::Kilometer: return O3DS::Data::DistanceUnit_Kilometer;
	case O3DS::DistanceUnit::Inch: return O3DS::Data::DistanceUnit_Inch;
	case O3DS::DistanceUnit::Foot: return O3DS::Data::DistanceUnit_Foot;
	case O3DS::DistanceUnit::Mile: return O3DS::Data::DistanceUnit_Mile;
	case O3DS::DistanceUnit::LightYear: return O3DS::Data::DistanceUnit_LightYear;
	case O3DS::DistanceUnit::Parsec: return O3DS::Data::DistanceUnit_Parsec;
	}
	return O3DS::Data::DistanceUnit_Unknown;
}	

enum O3DS::DistanceUnit distUnit(O3DS::Data::DistanceUnit d)
{
	switch (d)
	{
	case O3DS::Data::DistanceUnit_Millimeter: return O3DS::DistanceUnit::Millimeter;
	case O3DS::Data::DistanceUnit_Centimeter: return O3DS::DistanceUnit::Centimeter;
	case O3DS::Data::DistanceUnit_Meter: return O3DS::DistanceUnit::Meter;
	case O3DS::Data::DistanceUnit_Kilometer: return O3DS::DistanceUnit::Kilometer;
	case O3DS::Data::DistanceUnit_Inch: return O3DS::DistanceUnit::Inch;
	case O3DS::Data::DistanceUnit_Foot: return O3DS::DistanceUnit::Foot;
	case O3DS::Data::DistanceUnit_Mile: return O3DS::DistanceUnit::Mile;
	case O3DS::Data::DistanceUnit_LightYear: return O3DS::DistanceUnit::LightYear;
	case O3DS::Data::DistanceUnit_Parsec: return O3DS::DistanceUnit::Parsec;
	}
	return O3DS::DistanceUnit::Unknown;
}


namespace O3DS
{
	/////////////////////////////////////////
	// Transform 

	Transform::Transform(const std::string& name, int parentId, void *ref)
		: translation(0, 0, 0)
		, rotation(Eigen::Quaterniond::Identity())
		, scale(1, 1, 1)
		, mMatrix(Matrix::Identity())
		, mWorldMatrix(Matrix::Identity())
		, bWorldMatrix(false)
		, mName(name)
		, mParentId(parentId)
		, mReference(ref)
	{}

	Transform::Transform(int parentId)
		: translation(0, 0, 0)
		, rotation(Eigen::Quaterniond::Identity())
		, scale(1, 1, 1)
		, mMatrix(Matrix::Identity())
		, mWorldMatrix(Matrix::Identity())
		, bWorldMatrix(false)
		, mName()
		, mParentId(parentId)
		, mReference(nullptr)
	{}

	Transform::Transform()
		: translation(0, 0, 0)
		, rotation(Eigen::Quaterniond::Identity())
		, scale(1, 1, 1)
		, mMatrix(Matrix::Identity())
		, mWorldMatrix(Matrix::Identity())
		, bWorldMatrix(false)
		, mName()
		, mParentId(-1)
		, mReference(nullptr)
	{}

	Transform::Transform(const Transform& other)
	{
		//translation.value = other.translation.value.eval();	
		translation.value.x() = other.translation.value.x();
		translation.value.y() = other.translation.value.y();
		translation.value.z() = other.translation.value.z();

		translation.lastSentValue = Eigen::Vector3d::Zero();
		rotation.value = Eigen::Quaterniond(other.rotation.value);
		rotation.lastSentValue = Eigen::Quaterniond::Identity();

		scale.value = other.scale.value.eval();
		scale.lastSentValue = Eigen::Vector3d::Zero();

		mMatrix = other.mMatrix.eval();

		mWorldMatrix = other.mMatrix.eval();

		bWorldMatrix = other.bWorldMatrix;

		for(auto &m : other.mMatrices) {
			mMatrices.push_back(TransformMatrix(m.value.eval()));
		}

		for(auto &op : other.mTransformOrder) {
			mTransformOrder.push_back(op);
		}

		mName = other.mName;
		mParentId = other.mParentId;
		mReference = nullptr; // probably not a good idea to copy this.
	}

	void Transform::update()
	{
		// No implementation here

		bWorldMatrix = false;

		mMatrix = Matrix::Identity();

		int matrixId = 0;

		for (auto op : mTransformOrder)
		{
			if (op == O3DS::TTranslation)
			{
				mMatrix = mMatrix * translate(translation.value);
			}
			if (op == O3DS::TRotation)
			{
				mMatrix = mMatrix * rotation.asMatrix();
			}
			if (op == O3DS::TScale)
			{
				mMatrix = mMatrix * O3DS::scale(scale.value);
			}
			if (op == O3DS::TMatrix)
			{
				mMatrix = mMatrix * mMatrices[matrixId++].value;
			}
		}
	}

	bool Transform::allFinite()
	{
		if (!mMatrix.allFinite())      return false;
		if (!mWorldMatrix.allFinite()) return false;

		if (!translation.value.allFinite()) return false;
		if (!scale.value.allFinite())       return false;

		if (!rotation.value.coeffs().allFinite()) return false;
		// coeffs() = (x, y, z, w)

		for (const auto& i : mMatrices)
		{
			if (!i.value.allFinite())
				return false;
		}

		return true;
	}

	bool Transform::operator==(const Transform &other) const
	{
		if (this->mName != other.mName) return false;
		if (this->mParentId != other.mParentId) return false;

		if (this->translation.value != other.translation.value) return false;

		auto a = this->rotation.value.normalized();
		auto b = other.rotation.value.normalized();
		auto d = a.angularDistance(b);
		if (d > 1e-6) { return false; }

		if (this->scale.value != other.scale.value) return false;

		if (this->mTransformOrder != other.mTransformOrder) return false;

		if (this->mMatrices.size() != other.mMatrices.size()) return false;
		for (size_t i = 0; i < this->mMatrices.size(); i++)
		{
			if (this->mMatrices[i].value != other.mMatrices[i].value)
				return false;
		}

		return true;
	}

	flatbuffers::Offset<O3DS::Data::Transform> Transform::serialize(flatbuffers::FlatBufferBuilder& builder)
	{
		int matrixId = 0;

		std::vector<O3DS::Data::Matrix> matrices;
		std::vector<int8_t> components;

		O3DS::Data::Translation oTranslation;
		O3DS::Data::Rotation oRotation;
		O3DS::Data::Scale oScale;

		this->translation >> oTranslation;
		this->rotation >> oRotation;
		this->scale >> oScale;

		this->translation.sent();
		this->rotation.sent();

		for (const auto component : this->mTransformOrder) {
			if (component == O3DS::TTranslation) {
				components.push_back(O3DS::Data::Component::Component_Translation);
			}

			if (component == O3DS::TRotation) {
				components.push_back(O3DS::Data::Component::Component_Rotation);
			}

			if (component == O3DS::TScale) {
				components.push_back(O3DS::Data::Component::Component_Scale);
			}

			if (component == O3DS::TMatrix) {
				components.push_back(O3DS::Data::Component::Component_Matrix);
			}
		}

		for (int i = 0; i < this->mMatrices.size(); i++) {
			// Copy all matrices.  This allows embedding other data (offsets)
			O3DS::Data::Matrix matrix;
			this->mMatrices[matrixId++] >> matrix;
			matrices.push_back(matrix);
		}

		auto oTransformName = builder.CreateString(this->mName);

		auto ovMatrices = builder.CreateVectorOfStructs(matrices);

		auto ovComponents = builder.CreateVector(components);

		return CreateTransform(builder, this->mParentId, oTransformName,
			&oTranslation, &oRotation, &oScale,
			ovMatrices, ovComponents);
	}

	void Transform::parse(const O3DS::Data::Transform* inTransform)
	{
		this->mName = inTransform->name()->str();
		this->mParentId = inTransform->parent();

		auto inTranslation = inTransform->translation();
		auto inRotation    = inTransform->rotation();
		auto inScale       = inTransform->scale();

		if (inTranslation) { *inTranslation >> this->translation; }
		if (inRotation)    { *inRotation >> this->rotation; }
		if (inScale)       { *inScale >> this->scale; }

		// Add the components to the transform stack in the order they are defined.
		auto inComponents = inTransform->components();

		for (int8_t componentId : *inComponents)
		{
			if (componentId == O3DS::Data::Component::Component_Translation)
			{
				this->mTransformOrder.push_back(O3DS::TTranslation);
			}
			if (componentId == O3DS::Data::Component::Component_Rotation)
			{
				this->mTransformOrder.push_back(O3DS::TRotation);
			}
			if (componentId == O3DS::Data::Component::Component_Scale)
			{
				this->mTransformOrder.push_back(O3DS::TScale);
			}
			if (componentId == O3DS::Data::Component::Component_Matrix)
			{
				this->mTransformOrder.push_back(O3DS::TMatrix);
			}
		}

		auto inMatrix = inTransform->matrix();

		auto ovMatrices = inTransform->matrix();
		for (auto eachMatrix : *inMatrix) {
			O3DS::TransformMatrix matrix;
			*eachMatrix >> matrix;
			this->mMatrices.push_back(matrix);
		}
	}

	void Transform::setOrderTRS()
	{
		mTransformOrder.clear();
		mTransformOrder.push_back(O3DS::TTranslation);
		mTransformOrder.push_back(O3DS::TRotation);
		mTransformOrder.push_back(O3DS::TScale);
	
	}

	///////////////////////////////
	// Transform List

	TransformList::~TransformList()
	{
		mItems.clear();
	}

	size_t TransformList::size() const
	{
		return mItems.size();
	}	

	void TransformList::clear() {
		mItems.clear();	
	}

	void TransformList::update()
	{
		for (auto& i : mItems)
			i->update();
	}

	TransformList::iterator TransformList::begin() { return { mItems.begin() }; }
	TransformList::iterator TransformList::end() { return { mItems.end() }; }

	Transform* TransformList::at(size_t id)
	{
		if (id >= mItems.size()) return nullptr;
		return mItems[id].get();
	}

	Transform* TransformList::operator[](size_t id) { return mItems[id].get(); }

	Transform* TransformList::find(const std::string& name)
	{
		for (size_t i = 0; i < mItems.size(); i++)
		{
			if (mItems[i]->mName == name)
				return mItems[i].get();
		}
		return nullptr;
	}

	bool TransformList::operator ==(const TransformList& other) const
	{
		if (mItems.size() != other.mItems.size())
			return false;

		// TODO - allow for out of order compare of lists
		for (size_t i = 0; i < mItems.size(); i++)
		{
			if (mItems[i]->operator==(*other.mItems[i]) == false) {
				return false;
			}
		}
		return true;
	}
	
	//////////////////////////////
	// Subject

	Subject::Subject(void* ref)
		: mReference(ref)
		, mEnabled(true)
	{}

	Subject::Subject(const std::string& name, const std::string& uuid, void* ref)
		: mName(name)
		, mUuid(uuid)
		, mReference(ref)
		, mEnabled(true)
	{}


	void Subject::parseUpdate(const O3DS::Data::SubjectUpdate* inUpdate)
	{
		std::string uuid = inUpdate->uuid()->str();
		int id;

		// Update TRS

		for (const O3DS::Data::TranslationUpdate* inTranslation : *inUpdate->translation())
		{
			id = inTranslation->i();
			if (id < this->mTransforms.size()) {
				*inTranslation >> this->mTransforms[id]->translation;
			}
		}

		for (auto inRotation : *inUpdate->rotation())
		{
			id = inRotation->i();
			if (id < this->mTransforms.size()) {
				*inRotation >> this->mTransforms[id]->rotation;
			}
		}

		for (const auto& inScale : *inUpdate->scale())
		{
			id = inScale->i();
			if (id < this->mTransforms.size()) {
				*inScale >> this->mTransforms[id]->scale;
			}
		}
	}

	void Subject::parse(const O3DS::Data::SubjectData* inSubject, TransformBuilder* builder)
	{
		std::string subjectName = inSubject->name()->str();
		std::string subjectUuid = inSubject->uuid()->str();

		this->mName = subjectName;
		this->mUuid = subjectUuid;

		// Get the nodes (transforms) for this subject
		auto ovNodes = inSubject->nodes();

		// Clear the subject and add the transforms.
		//
		// The clear belongs here rather than at the call site: a full packet
		// re-states a subject's whole transform list, so without it a
		// re-parsed subject grows by its own joint count on every keyframe.
		// SubjectList::parse() cleared performers and rigidbodies before
		// calling this and did not clear cameras, so a camera accumulated.
		// Found downstream in PeelUELink, which had carried this line as a
		// local patch since 2026-09-17.
		this->mTransforms.clear();

		for (int n = 0; n < (int)ovNodes->size(); n++)
		{
			Transform* transform = this->addTransform(builder);
			transform->parse(ovNodes->Get(n));
		}
	}

	bool Subject::allFinite()
	{
		for (auto i : mTransforms) {
			if (!i->allFinite()) {
				mError = "Invalid transform: " + i->mName;
				return false;
			}
		}
		return true;
	}

	Transform* Subject::addTransform(TransformBuilder* builder)
	{
		std::unique_ptr<Transform> transform;
		Transform* ret = nullptr;
		if (builder) transform = builder->build();
		else         transform = std::make_unique<Transform>();
		ret = transform.get();
		mTransforms.mItems.push_back(std::move(transform));
		return ret;
	}

	Transform* Subject::addTransform(const std::string& name, int parentId, TransformBuilder* builder)
	{
		auto ret = addTransform(builder);
		ret->mName = name;
		ret->mParentId = parentId;
		return ret;
	}

	void Subject::addTransform(std::unique_ptr<Transform> item)
	{
		mTransforms.mItems.push_back(std::move(item));
	}

	void Subject::clearTransforms()
	{
		mTransforms.clear();	
	}

	void Subject::clearAll()
	{
		mTransforms.clear();
		mName.clear();
		mUuid.clear();
		mReference = nullptr;
		mError.clear();
		mCurveNames.clear();
		mCurveValues.clear();
	}

	flatbuffers::Offset<O3DS::Data::Curves> Subject::serializeCurves(flatbuffers::FlatBufferBuilder& builder)
	{
		auto uuid = builder.CreateString(mUuid);
		auto name = builder.CreateString(mName);
		auto names = builder.CreateVectorOfStrings(mCurveNames);
		return O3DS::Data::CreateCurves(builder, uuid, name, names);
	}

	flatbuffers::Offset<O3DS::Data::CurvesUpdate> Subject::serializeCurvesUpdate(flatbuffers::FlatBufferBuilder& builder, size_t& count)
	{
		auto uuid = builder.CreateString(mUuid);
		auto values = builder.CreateVector(mCurveValues);
		++count;
		return O3DS::Data::CreateCurvesUpdate(builder, uuid, values);
	}

	void Subject::update()
	{
		mTransforms.update();
	}

	size_t Subject::size()
	{
		return mTransforms.mItems.size();
	}

	bool Subject::calcMatrices(O3DS::ConversionContext* conv)
	{
		// A curve set has no transforms, so no root - not an error. Without
		// this, one curves subject would fail the parse of every packet,
		// because SubjectList::parse() checks the whole list.
		if (mTransforms.mItems.empty() && dynamic_cast<CurveSubject*>(this))
			return true;

		for (Transform* transform : this->mTransforms)
		{
			if (!transform->allFinite())
			{
				mError = "Invalid xform: " + transform->mName;
				return false;
			}

			transform->update();

			if (!transform->allFinite()) {
				mError = "Bad calc for: " + transform->mName;
				return false;
			}
		}

		// Calculate world matrix

		// Find the root first
		int rootCount = 0;
		for (Transform* transform : this->mTransforms) {
			if (transform->mParentId == -1)
			{
				// No Parent - matrix is world matrix
				transform->mWorldMatrix = transform->mMatrix;
				transform->bWorldMatrix = true;
				rootCount++;
			}
		}

		if (rootCount == 0)
		{
			mError = "Could not find a root";
			return false;
		}
		if (rootCount > 1)
		{
			mError = "More than one root found";
			return false;
		}

		bool done = false;
		int iterations = 0;
		while (!done)
		{
			if (++iterations > this->mTransforms.size())
			{
				mError = "Cycle detected in transform hierarchy";
				return false;
			}

			// Assume we are done, and flag as not done when we do work
			done = true;
			for (int transformId = 0; transformId < this->mTransforms.size(); transformId++)
			{

				auto transform = this->mTransforms[transformId];
				if (transform->bWorldMatrix) {
					continue;
				}

				if (transformId == transform->mParentId)
				{
					std::ostringstream oss;
					oss << "ParentId of " << transform->mName << " points to self (" << transformId << ")";
					mError = oss.str();
					return false;
				}

				if (transform->mParentId < 0 || transform->mParentId >= this->mTransforms.size())
				{
					mError = "Invalid Parent Id";
					return false;
				}

				auto parentTransform = this->mTransforms[transform->mParentId];
				if (!parentTransform->bWorldMatrix)
				{
					// Parent has not been calculated yet - will get on next outer loop
					continue;
				}

				transform->mWorldMatrix = parentTransform->mWorldMatrix * transform->mMatrix;
				transform->bWorldMatrix = true;

				if (!transform->mWorldMatrix.allFinite()) {
					mError = "WM Error: " + transform->mName;
					return false;
				}
				done = false;
			}
		}


		if (conv && !conv->isIdentity())
		{
			for (int transformId = 0; transformId < this->mTransforms.size(); transformId++) {
				auto transform = this->mTransforms[transformId];
				conv->convertMatrix(transform->mWorldMatrix);
			}
		}		

		return true;
	}

	flatbuffers::Offset<O3DS::Data::SubjectData> Subject::serialize(flatbuffers::FlatBufferBuilder& builder)
	{
		auto oSubjectName = builder.CreateString(this->mName);
		auto oSubjectUuid = builder.CreateString(this->mUuid);
		std::vector<flatbuffers::Offset<O3DS::Data::Transform>> ovSkeleton;

		for (Transform* t : this->mTransforms) {
						
			ovSkeleton.push_back(t->serialize(builder));
		}

		auto transforms = builder.CreateVector(ovSkeleton);
		return CreateSubjectData(builder, transforms, oSubjectName, oSubjectUuid);
	}

	flatbuffers::Offset<O3DS::Data::SubjectUpdate> Subject::serializeUpdate(flatbuffers::FlatBufferBuilder& builder, size_t &count, double deltaThreshold)
	{
		auto oSubjectName = builder.CreateString(this->mName);
		auto oSubjectUuid = builder.CreateString(this->mUuid);

		std::vector<O3DS::Data::TranslationUpdate> translations;
		std::vector<O3DS::Data::RotationUpdate> rotations;
		std::vector<O3DS::Data::ScaleUpdate> scales;

		for (int transformId=0; transformId < this->mTransforms.size(); transformId++)
		{
			const auto& t = this->mTransforms[transformId];

			if (!t->allFinite())
			{
				mError = "Transform has non-finite values: " + t->mName;
				continue;
			}
			if (t->translation.delta() > deltaThreshold)
			{
				translations.push_back(O3DS::Data::TranslationUpdate(
					(float)t->translation.value.x(),
					(float)t->translation.value.y(),
					(float)t->translation.value.z(), transformId));
				t->translation.sent();
				count++;
			}

			auto delta = t->rotation.delta();
			if (delta > deltaThreshold)
			{
				rotations.push_back(O3DS::Data::RotationUpdate(
					(float)t->rotation.value.x(),
					(float)t->rotation.value.y(),
					(float)t->rotation.value.z(),
					(float)t->rotation.value.w(), transformId));
				t->rotation.sent();
				count++;
			}

			/*
			if (t->scale.delta() > 0.001)
			{
				scales.push_back(O3DS::Data::ScaleUpdate(
					(float)t->scale.value.v[0],
					(float)t->scale.value.v[1],
					(float)t->scale.value.v[2], transformId));
				t->scale.sent();
			}*/

		}

		

		auto tr = builder.CreateVectorOfStructs(translations);
		auto ro = builder.CreateVectorOfStructs(rotations);
		auto sc = builder.CreateVectorOfStructs(scales);
		return CreateSubjectUpdate(builder, tr, ro, sc, oSubjectUuid);
	}



	//////////////////////////////
	// RigidbodySubject

	RigidbodySubject::RigidbodySubject(void* ref)
		: Subject(ref)
	{}

	RigidbodySubject::RigidbodySubject(const std::string& name, const std::string& uuid, void* ref)
		: Subject(name, uuid, ref)
	{}

	void RigidbodySubject::parse(const O3DS::Data::Rigidbody* data, RigidbodyBuilder* builder)
	{
		Subject::parse(data->data(), builder);
	}

	void RigidbodySubject::parseUpdate(const O3DS::Data::RigidbodyUpdate* inUpdate)
	{
		Subject::parseUpdate(inUpdate->data());
	}

	//! Flatbuffer serialization
	flatbuffers::Offset<O3DS::Data::Rigidbody> RigidbodySubject::serialize(flatbuffers::FlatBufferBuilder& builder)
	{
		auto oSubjectData = Subject::serialize(builder);
		return CreateRigidbody(builder, oSubjectData);

	}

	//!	Flatbuffers serialization of updates only
	flatbuffers::Offset<O3DS::Data::RigidbodyUpdate> RigidbodySubject::serializeUpdate(flatbuffers::FlatBufferBuilder& builder, size_t& count, double deltaThreshold)
	{
		auto oSubjectUpdate = Subject::serializeUpdate(builder, count, deltaThreshold);
		return CreateRigidbodyUpdate(builder, oSubjectUpdate);
	}



	//////////////////////////////
	// PerformerSubject

	PerformerSubject::PerformerSubject(void* ref)
		: Subject(ref)
	{}

	PerformerSubject::PerformerSubject(const std::string& name, const std::string& uuid, void* ref)
		: Subject(name, uuid, ref)
	{}

	void PerformerSubject::parse(const O3DS::Data::Performer* data, JointBuilder* builder)
	{
		Subject::parse(data->data(), builder);
	}

	void PerformerSubject::parseUpdate(const O3DS::Data::PerformerUpdate* inUpdate)
	{
		Subject::parseUpdate(inUpdate->data());
	}

	//! Flatbuffer serialization
	flatbuffers::Offset<O3DS::Data::Performer> PerformerSubject::serialize(flatbuffers::FlatBufferBuilder& builder)
	{
		auto oSubjectData = Subject::serialize(builder);
		return CreatePerformer(builder, oSubjectData);	
	}

	//!	Flatbuffers serialization of updates only
	flatbuffers::Offset<O3DS::Data::PerformerUpdate> PerformerSubject::serializeUpdate(flatbuffers::FlatBufferBuilder& builder, size_t& count, double deltaThreshold)
	{
		auto oSubjectUpdate = Subject::serializeUpdate(builder, count, deltaThreshold);
		return CreatePerformerUpdate(builder, oSubjectUpdate);	
	}


	//////////////////////////////////
	// Camera Subject

	CameraSubject::CameraSubject(void* ref)
		: Subject(ref)
		, filmBackWidth(0.f)
		, filmBackHeight(0.f)
		, focalLength(0.f)
		, aspect(0.f)
		, focusDistance(0.f)
		, aperture(0.f)
		, sentFocalLength(std::numeric_limits<float>::quiet_NaN())
		, sentFocusDistance(std::numeric_limits<float>::quiet_NaN())
		, sentAperture(std::numeric_limits<float>::quiet_NaN())
	{}

	CameraSubject::CameraSubject(const std::string& name, const std::string& uuid, void* ref)
		: Subject(name, uuid, ref)
		, filmBackWidth(0.f)
		, filmBackHeight(0.f)
		, focalLength(0.f)
		, aspect(0.f)
		, focusDistance(0.f)
		, aperture(0.f)
		, sentFocalLength(std::numeric_limits<float>::quiet_NaN())
		, sentFocusDistance(std::numeric_limits<float>::quiet_NaN())
		, sentAperture(std::numeric_limits<float>::quiet_NaN())
	{}

	void CameraSubject::parse(const O3DS::Data::Camera* inCamera, CameraBuilder* builder)
	{
		Subject::parse(inCamera->data(), builder);

		this->filmBackWidth = inCamera->filmback_width();
		this->filmBackHeight = inCamera->filmback_height();
	}

	void CameraSubject::parseUpdate(const O3DS::Data::CameraUpdate* inCameraUpdate)
	{
		Subject::parseUpdate(inCameraUpdate->data());
		this->focalLength = inCameraUpdate->focal_length();
		this->focusDistance = inCameraUpdate->focus_distance();
		this->aperture = inCameraUpdate->aperture();
	}

	flatbuffers::Offset<O3DS::Data::Camera> CameraSubject::serialize(flatbuffers::FlatBufferBuilder& builder)
	{
		auto oSubject = Subject::serialize(builder);
		return CreateCamera(builder, oSubject, this->filmBackWidth, this->filmBackHeight);
	}

	flatbuffers::Offset<O3DS::Data::CameraUpdate> CameraSubject::serializeUpdate(
		flatbuffers::FlatBufferBuilder& builder, 
		size_t& count, 
		double deltaThreshold)
	{
		auto updateData = Subject::serializeUpdate(builder, count, deltaThreshold);
		// The lens always rides in the update; a change in it counts, so an
		// update whose only news is the lens is not an "empty" one that the
		// sender drops. Any change counts (lens values are not on the
		// transform's scale, so the transform threshold does not apply).
		if (focalLength != sentFocalLength || focusDistance != sentFocusDistance || aperture != sentAperture)
		{
			sentFocalLength = focalLength;
			sentFocusDistance = focusDistance;
			sentAperture = aperture;
			count++;
		}
		return CreateCameraUpdate(builder, updateData, focalLength, focusDistance, aperture);
	}



	//////////////////////////////
	// Subject List

	SubjectList::SubjectList()
		: mTime(0.0)
		, mDeltaThreshold(1e-6 /*std::numeric_limits<double>::min()*/)
	{}

	SubjectList::~SubjectList()
	{}

	bool SubjectList::allFinite()
	{
		for (const auto& s : mItems)
		{
			if (!s->allFinite()) {
				mError = s->mError;
				return false;
			}
		}
		return true;
	}

	void SubjectList::update()
	{
		for (auto& i : mItems)
		{
			i->update();
		}
	}

	size_t SubjectList::activeCount() const
	{
		size_t ret = 0;
		for (const auto& subject : mItems)
		{
			if (subject->mEnabled) {
				ret++;
			}
		}

		return ret;
	}

	// Build the root table.
	//
	// Written against SubjectListBuilder rather than CreateSubjectList()
	// because the time envelope takes the field count past thirty, and a
	// thirty-argument positional call is exactly where a field ends up written
	// into its neighbour's slot - both are scalars, both compile, and the
	// resulting packet is wrong in a way no verifier can see. Named setters
	// also mean an appended field is one added line here, not a re-count of
	// every call site.
	static flatbuffers::Offset<O3DS::Data::SubjectList> createRoot(
		flatbuffers::FlatBufferBuilder& builder,
		flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<O3DS::Data::Performer>>>       performers,
		flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<O3DS::Data::PerformerUpdate>>> performerUpdates,
		flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<O3DS::Data::Rigidbody>>>       rigidbodies,
		flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<O3DS::Data::RigidbodyUpdate>>> rigidbodyUpdates,
		flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<O3DS::Data::Camera>>>          cameras,
		flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<O3DS::Data::CameraUpdate>>>    cameraUpdates,
		double timestamp,
		flatbuffers::Offset<flatbuffers::String> timecode,
		const Context& context,
		const TimeEnvelope& env,
		flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<O3DS::Data::Curves>>>         curves,
		flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<O3DS::Data::CurvesUpdate>>>   curveUpdates)
	{
		O3DS::Data::SubjectListBuilder b(builder);

		// Only when there are any, so a packet with no curves is byte for
		// byte what a 1.0.6 sender wrote.
		if (!curves.IsNull())            b.add_curves(curves);
		if (!curveUpdates.IsNull())      b.add_curve_updates(curveUpdates);

		if (!performers.IsNull())        b.add_performers(performers);
		if (!performerUpdates.IsNull())  b.add_performer_updates(performerUpdates);
		if (!rigidbodies.IsNull())       b.add_rigidbodies(rigidbodies);
		if (!rigidbodyUpdates.IsNull())  b.add_rigidbody_updates(rigidbodyUpdates);
		if (!cameras.IsNull())           b.add_cameras(cameras);
		if (!cameraUpdates.IsNull())     b.add_camera_updates(cameraUpdates);

		b.add_time(timestamp);
		b.add_timecode(timecode);

		b.add_x_axis(dir(context.mX));
		b.add_y_axis(dir(context.mY));
		b.add_z_axis(dir(context.mZ));
		b.add_distance_unit(distUnit(context.mDistance));

		// version 0 means "this sender sets no envelope", so write nothing at
		// all rather than a row of zeroes that reads as a real app-steady
		// clock at estimated quality.
		if (env.valid())
		{
			b.add_time_version(env.version);
			b.add_clock_domain(env.clockDomain);
			b.add_clock_instance(env.clockInstance);
			b.add_time_ns(env.ns);
			b.add_time_quality(env.quality);
			b.add_time_source(env.source);
			b.add_restamp_reason(env.restampReason);

			b.add_has_device_time(env.hasDeviceTime);
			b.add_device_instance(env.deviceInstance);
			b.add_device_ns(env.deviceNs);

			b.add_has_timecode(env.hasTimecode);
			b.add_timecode_kind(env.timecodeKind);
			b.add_timecode_instance(env.timecodeInstance);
			b.add_timecode_ns(env.timecodeNs);

			b.add_has_smpte(env.hasSmpte);
			b.add_tc_hours(env.hours);
			b.add_tc_minutes(env.minutes);
			b.add_tc_seconds(env.seconds);
			b.add_tc_frames(env.frames);
			b.add_tc_subframe(env.subframe);
			b.add_tc_subframes(env.subframes);
			b.add_rate_code(env.rateCode);
			b.add_drop_frame(env.dropFrame);
			b.add_rate_num(env.rateNum);
			b.add_rate_den(env.rateDen);
		}

		return b.Finish();
	}

	bool SubjectList::serialize(std::vector<char> &outbuf, double timestamp, const std::string &timecode)
	{
		if (!allFinite()) {
			// All finite should set the error with the invalid joint name
			return false;
		}

		if(timestamp == 0.0) timestamp = GetTime();

		flatbuffers::FlatBufferBuilder builder;

		// Subjects

		std::vector<flatbuffers::Offset<O3DS::Data::Performer> > outPerformers;
		std::vector<flatbuffers::Offset<O3DS::Data::Rigidbody> > outRigidbodies;
		std::vector<flatbuffers::Offset<O3DS::Data::Camera> >    outCameras;

		std::vector<flatbuffers::Offset<O3DS::Data::PerformerUpdate>> outPerformerUpdates;
		std::vector<flatbuffers::Offset<O3DS::Data::RigidbodyUpdate>> outRigidbodyUpdates;
		std::vector<flatbuffers::Offset<O3DS::Data::CameraUpdate>>    outCameraUpdates;

		std::vector<flatbuffers::Offset<O3DS::Data::Curves>>          outCurves;
		std::vector<flatbuffers::Offset<O3DS::Data::CurvesUpdate>>    outCurveUpdates;

		size_t count = 0;

		for (const auto& subject : mItems)
		{
			if (subject->mEnabled) {
				// Curves first, for any kind: a CurveSubject is only these.
				if (subject->hasCurves()) {
					outCurves.push_back(subject->serializeCurves(builder));
					outCurveUpdates.push_back(subject->serializeCurvesUpdate(builder, count));
				}

				CameraSubject* cameraSubject = dynamic_cast<CameraSubject*>(subject.get());
				if (cameraSubject) {
					outCameras.push_back(cameraSubject->serialize(builder));
					outCameraUpdates.push_back(cameraSubject->serializeUpdate(builder, count, mDeltaThreshold));
				}

				PerformerSubject* performerSubject = dynamic_cast<PerformerSubject*>(subject.get());
				if (performerSubject) {
					outPerformers.push_back(performerSubject->serialize(builder));
					outPerformerUpdates.push_back(performerSubject->serializeUpdate(builder, count, mDeltaThreshold));

				}

				RigidbodySubject* rigidbodySubject = dynamic_cast<RigidbodySubject*>(subject.get());
				if (rigidbodySubject) {
					outRigidbodies.push_back(rigidbodySubject->serialize(builder));
					outRigidbodyUpdates.push_back(rigidbodySubject->serializeUpdate(builder, count, mDeltaThreshold));

				}				
			}
		}


		// Finish

		auto oTimecode = builder.CreateString(timecode);
		auto oPerformers = builder.CreateVector(outPerformers);
		auto oRigidbodies = builder.CreateVector(outRigidbodies);
		auto oCameras = builder.CreateVector(outCameras);
		auto ovPerformerUpdates = builder.CreateVector(outPerformerUpdates);
		auto ovRigidbodyUpdates = builder.CreateVector(outRigidbodyUpdates);
		auto ovCameraUpdates = builder.CreateVector(outCameraUpdates);

		flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<O3DS::Data::Curves>>> ovCurves;
		flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<O3DS::Data::CurvesUpdate>>> ovCurveUpdates;
		if (!outCurves.empty()) {
			ovCurves = builder.CreateVector(outCurves);
			ovCurveUpdates = builder.CreateVector(outCurveUpdates);
		}

		auto root = createRoot(builder,
			oPerformers, ovPerformerUpdates,
			oRigidbodies, ovRigidbodyUpdates,
			oCameras, ovCameraUpdates,
			timestamp, oTimecode,
			this->mContext, this->mTimeEnvelope,
			ovCurves, ovCurveUpdates);

		builder.Finish(root);

		finalize(builder, outbuf, 1);

		return true;
	}

	bool SubjectList::serializeRoster(std::vector<char>& outbuf, const std::string& senderId)
	{
		flatbuffers::FlatBufferBuilder builder;

		std::vector<flatbuffers::Offset<O3DS::Data::RosterEntry>> entries;
		for (const auto& subject : mItems)
		{
			if (!subject->mEnabled)
				continue;
			auto uuid = builder.CreateString(subject->mUuid);
			auto name = builder.CreateString(subject->mName);
			entries.push_back(O3DS::Data::CreateRosterEntry(builder, uuid, name));
		}

		auto oRoster = builder.CreateVector(entries);
		auto oSender = builder.CreateString(senderId);

		O3DS::Data::SubjectListBuilder b(builder);
		b.add_x_axis(dir(mContext.mX));
		b.add_y_axis(dir(mContext.mY));
		b.add_z_axis(dir(mContext.mZ));
		b.add_distance_unit(distUnit(mContext.mDistance));
		b.add_roster_version(1);
		b.add_sender_id(oSender);
		b.add_roster(oRoster);
		builder.Finish(b.Finish());

		finalize(builder, outbuf, 1);
		return true;
	}

	bool SubjectList::serializeUpdate(std::vector<char>& outbuf, size_t& count, double timestamp, const std::string& timecode)
	{		
		count = 0;

		if (!this->allFinite()) {
			// All finite should set the error with the invalid joint name
			return false;
		}

		if (timestamp == 0.0) { timestamp = GetTime(); }

		flatbuffers::FlatBufferBuilder builder;

		// Subjects

		std::vector<flatbuffers::Offset<O3DS::Data::PerformerUpdate>> outPerformerUpdates;
		std::vector<flatbuffers::Offset<O3DS::Data::RigidbodyUpdate>> outRigidbodyUpdates;
		std::vector<flatbuffers::Offset<O3DS::Data::CameraUpdate>>    outCameraUpdates;
		std::vector<flatbuffers::Offset<O3DS::Data::CurvesUpdate>>    outCurveUpdates;

		for (auto& subject : this->mItems)
		{
			if (subject->mEnabled) {
				if (subject->hasCurves()) {
					outCurveUpdates.push_back(subject->serializeCurvesUpdate(builder, count));
				}
				auto cameraSubject = dynamic_cast<CameraSubject*>(subject.get());
				if (cameraSubject) {
					outCameraUpdates.push_back(cameraSubject->serializeUpdate(builder, count, mDeltaThreshold));
					continue;
				}
				auto performerSubject = dynamic_cast<PerformerSubject*>(subject.get());
				if (performerSubject) {
					outPerformerUpdates.push_back(performerSubject->serializeUpdate(builder, count, mDeltaThreshold));
					continue;
				}
				auto rigidbodySubject = dynamic_cast<RigidbodySubject*>(subject.get());
				if (rigidbodySubject) {
					outRigidbodyUpdates.push_back(rigidbodySubject->serializeUpdate(builder, count, mDeltaThreshold));
					continue;
				}
			}
		}

		auto ovPerformerUpdates = builder.CreateVector(outPerformerUpdates);
		auto ovRigidbodyUpdates = builder.CreateVector(outRigidbodyUpdates);
		auto ovCameraUpdates = builder.CreateVector(outCameraUpdates);

		flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<O3DS::Data::CurvesUpdate>>> ovCurveUpdates;
		if (!outCurveUpdates.empty()) {
			ovCurveUpdates = builder.CreateVector(outCurveUpdates);
		}

		auto oTimecode = builder.CreateString(timecode);

		auto root = createRoot(builder,
			0, ovPerformerUpdates,
			0, ovRigidbodyUpdates,
			0, ovCameraUpdates,
			timestamp, oTimecode,
			this->mContext, this->mTimeEnvelope,
			0, ovCurveUpdates);

		builder.Finish(root);

		finalize(builder, outbuf, 2);

		return true;
	}


	bool SubjectList::parse(
		const char* data,
		size_t len,
		BuilderSet* builders,
		bool clearInactive)
	{
		// Cleared before anything can fail, so a rejected packet reports that it
		// carried nothing rather than the previous packet's subjects.
		mPacketUuids.clear();
		mRosterVersion = 0;
		mRosterSender.clear();
		mRoster.clear();

		if (data == nullptr) {
			mError = "Nullptr passed as data to parse";
			return false;
		}

		if (len < 8) {
			mError = "Buffer too small";
			return false;
		}

		std::uint32_t crc = CRC::Calculate(data + 8, len - 8, CRC::CRC_32());

		std::uint32_t flags;
		std::uint32_t check;
		std::memcpy(&flags, data, 4);
		std::memcpy(&check, data + 4, 4);

		mError = "";

		if (flags != 0x0001 && flags != 0x0002) {
			mError = "Invalid data structure";
			return false;
		}

		if (crc != check) {
			mError = "CRC Check failed";
			return false;
		}

		const uint8_t* fb = reinterpret_cast<const uint8_t*>(data + 8);
		size_t fb_len = len - 8;

		flatbuffers::Verifier verifier(fb, fb_len);
		if (!verifier.VerifyBuffer<O3DS::Data::SubjectList>()) {
			mError = "FlatBuffer verification failed";
			return false;
		}

		auto root = O3DS::Data::GetSubjectList(fb);

		O3DS::Context senderContext(
			dir(root->x_axis()),
			dir(root->y_axis()),
			dir(root->z_axis()),
			static_cast<O3DS::DistanceUnit>(root->distance_unit())
		);

		this->mTime = root->time();
		this->mTimecode = root->timecode() ? root->timecode()->str() : std::string();

		// The time envelope, or a cleared one when the sender predates it.
		// Cleared rather than left over from the previous packet: a stale
		// envelope beside a fresh mTime is worse than none, because it names a
		// clock and a rate for a count that was not measured on them.
		this->mTimeEnvelope = TimeEnvelope();
		if (root->time_version() != 0)
		{
			TimeEnvelope& env = this->mTimeEnvelope;
			env.version          = root->time_version();
			env.clockDomain      = root->clock_domain();
			env.clockInstance    = root->clock_instance();
			env.ns               = root->time_ns();
			env.quality          = root->time_quality();
			env.source           = root->time_source();
			env.restampReason    = root->restamp_reason();

			env.hasDeviceTime    = root->has_device_time();
			env.deviceInstance   = root->device_instance();
			env.deviceNs         = root->device_ns();

			env.hasTimecode      = root->has_timecode();
			env.timecodeKind     = root->timecode_kind();
			env.timecodeInstance = root->timecode_instance();
			env.timecodeNs       = root->timecode_ns();

			env.hasSmpte         = root->has_smpte();
			env.hours            = root->tc_hours();
			env.minutes          = root->tc_minutes();
			env.seconds          = root->tc_seconds();
			env.frames           = root->tc_frames();
			env.subframe         = root->tc_subframe();
			env.subframes        = root->tc_subframes();
			env.rateCode         = root->rate_code();
			env.dropFrame        = root->drop_frame();
			env.rateNum          = root->rate_num();
			env.rateDen          = root->rate_den();
		}

		if (root->roster_version() != 0)
		{
			mRosterVersion = root->roster_version();
			mRosterSender = root->sender_id() ? root->sender_id()->str() : std::string();
			if (auto roster = root->roster())
			{
				mRoster.reserve(roster->size());
				for (uint32_t i = 0; i < roster->size(); i++)
				{
					auto entry = roster->Get(i);
					mRoster.push_back({
						entry->uuid() ? entry->uuid()->str() : std::string(),
						entry->name() ? entry->name()->str() : std::string() });
				}
			}
		}

		auto performers_data = root->performers();
		auto performer_updates = root->performer_updates();
		auto cameras_data = root->cameras();
		auto cameras_updates = root->camera_updates();
		auto rigidbody_data = root->rigidbodies();
		auto rigidbody_updates = root->rigidbody_updates();

		if (!this->mContext.valid())
		{
			this->mContext = senderContext;
			conversion.reset();
		}
		else
		{
			conversion = std::make_unique<ConversionContext>(senderContext, this->mContext);
			if (!conversion->IsValid()) {
				mError = "Invalid context conversion";
				return false;
			}
			conversion->Initialize();
		}

		if (clearInactive) {
			// Clear the list before populating
			this->mItems.clear();
		}


		if (performers_data)
		{
			for (uint32_t i = 0; i < performers_data->size(); i++)
			{
				auto performer = performers_data->Get(i);
				std::string subjectUuid = performer->data()->uuid()->str();

				// Check to see if this subject already exists
				PerformerSubject* outPerformer = this->findOrAddSubject<PerformerSubject>(subjectUuid);
				JointBuilder* builder = nullptr;
				if (builders) { builder = builders->joint; }
				outPerformer->parse(performer, builder);
				mPacketUuids.insert(subjectUuid);
			}
		}

		if (performer_updates)
		{
			for (uint32_t i = 0; i < performer_updates->size(); i++)
			{
				auto inUpdate = performer_updates->Get(i);
				std::string uuid = inUpdate->data()->uuid()->str();

				// Find the subject to update, by uuid
				PerformerSubject* outSubject = this->findSubjectByUuid<PerformerSubject>(uuid);
				if (outSubject) {
					outSubject->parseUpdate(inUpdate);
					mPacketUuids.insert(uuid);
				}
			}
		}

		if (rigidbody_data)
		{
			for (uint32_t i = 0; i < rigidbody_data->size(); i++)
			{
				auto rigidbody = rigidbody_data->Get(i);
				std::string subjectUuid = rigidbody->data()->uuid()->str();

				// Check to see if this subject already exists
				RigidbodySubject* outRigidbody = this->findOrAddSubject<RigidbodySubject>(subjectUuid);
				RigidbodyBuilder* builder = nullptr;
				if (builders) { builder = builders->rigidbody; }
				outRigidbody->parse(rigidbody, builder);
				mPacketUuids.insert(subjectUuid);
			}
		}

		if (rigidbody_updates)
		{
			for (uint32_t i = 0; i < rigidbody_updates->size(); i++)
			{
				auto inUpdate = rigidbody_updates->Get(i);
				std::string uuid = inUpdate->data()->uuid()->str();

				// Find the subject to update, by uuid
				RigidbodySubject* outSubject = this->findSubjectByUuid<RigidbodySubject>(uuid);
				if (outSubject) {
					outSubject->parseUpdate(inUpdate);
					mPacketUuids.insert(uuid);
				}
			}
		}

		if (cameras_data)
		{
			for (uint32_t i = 0; i < cameras_data->size(); i++)
			{
				auto oCamera = cameras_data->Get(i);
				std::string uuid = oCamera->data()->uuid()->str();
				CameraSubject *camera = this->findOrAddSubject<CameraSubject>(uuid);
				CameraBuilder* builder = nullptr;
				if (builders) { builder = builders->camera; }
				camera->parse(oCamera, builder);
				mPacketUuids.insert(uuid);
			}
		}

		if(cameras_updates)
		{
			for (uint32_t i = 0; i < cameras_updates->size(); i++)
			{
				auto inCam = cameras_updates->Get(i);
				std::string uuid = inCam->data()->uuid()->str();

				auto camera = this->findSubjectByUuid<CameraSubject>(uuid);
				if (camera) {
					camera->parseUpdate(inCam);
					mPacketUuids.insert(uuid);
				}
			}
		}

		// Curves after every other kind, so a curve set whose uuid a
		// performer, rigidbody or camera in this packet (or an earlier one)
		// carries lands on that subject. Any other uuid is a curve set of its
		// own (CurveSubject).
		if (auto curves_data = root->curves())
		{
			for (uint32_t i = 0; i < curves_data->size(); i++)
			{
				auto inCurves = curves_data->Get(i);
				if (!inCurves->uuid())
					continue;
				std::string uuid = inCurves->uuid()->str();

				Subject* subject = this->findSubjectByUuid<Subject>(uuid);
				if (!subject) {
					subject = this->findOrAddSubject<CurveSubject>(uuid);
				}
				if (dynamic_cast<CurveSubject*>(subject) && inCurves->name()) {
					subject->mName = inCurves->name()->str();
				}

				std::vector<std::string> names;
				if (auto inNames = inCurves->names()) {
					names.reserve(inNames->size());
					for (uint32_t k = 0; k < inNames->size(); k++) {
						auto n = inNames->Get(k);
						names.push_back(n ? n->str() : std::string());
					}
				}
				if (names != subject->mCurveNames) {
					subject->mCurveNames = std::move(names);
					subject->mCurveValues.assign(subject->mCurveNames.size(), 0.0f);
				}
				mPacketUuids.insert(uuid);
			}
		}

		if (auto curve_updates = root->curve_updates())
		{
			for (uint32_t i = 0; i < curve_updates->size(); i++)
			{
				auto inUpdate = curve_updates->Get(i);
				if (!inUpdate->uuid() || !inUpdate->values())
					continue;
				std::string uuid = inUpdate->uuid()->str();

				// Values only for a subject whose names arrived, and only in
				// their count: an update before the first full packet, or one
				// from before a names change, has no order to be read in.
				Subject* subject = this->findSubjectByUuid<Subject>(uuid);
				auto values = inUpdate->values();
				if (subject && !subject->mCurveNames.empty()
					&& values->size() == subject->mCurveNames.size())
				{
					subject->mCurveValues.assign(values->begin(), values->end());
					mPacketUuids.insert(uuid);
				}
			}
		}

		if (!allFinite()) {
			// All finite should set the error with the invalid joint name
			return false;
		}

		if (!calcMatrices()) {
			return false;
		}
		
		return true;
	}

	bool SubjectList::calcMatrices()
	{
		for (const auto& subject : mItems) {
			if (!subject->calcMatrices(conversion.get())) {
				mError = subject->mError;
				return false;
			}
		}
		return true;
	}

	void finalize(flatbuffers::FlatBufferBuilder& builder, std::vector<char>& outbuf, std::uint32_t flags)
	{
		outbuf.resize(0);

		uint8_t* buf = builder.GetBufferPointer();
		int size = builder.GetSize();

		// Flags
		//std::uint32_t flags = 0x0001;
		const char* flagptr = (const char*)&flags;
		std::copy(flagptr, flagptr + 4, back_inserter(outbuf));

		// Checksum
		std::uint32_t crc = CRC::Calculate(buf, size, CRC::CRC_32());
		const char* crcptr = (const char*)&crc;
		std::copy(crcptr, crcptr + 4, back_inserter(outbuf));

		// Data
		std::copy(buf, buf + size, back_inserter(outbuf));
	}


} // namespace O3DS


