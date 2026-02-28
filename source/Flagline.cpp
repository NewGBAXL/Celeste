#include "Flagline.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/math.h>

#include "Monocle/SimpleCurve.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2935555281u, ::Celeste::Flagline::Cloth, ThisTypeBaseTypesInfo);

Flagline::Cloth::Cloth() : Color(0), Height(0), Length(0), Step(0)
{
}


RTTI_INFO_IMPL_HASH(2893826089u, ::Celeste::Flagline, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Vector2 Flagline::get_From()
{
    return Monocle::Component::get_Entity()->Position;
}

Flagline::Flagline(Microsoft::Xna::Framework::Vector2 to, Microsoft::Xna::Framework::Color lineColor, Microsoft::Xna::Framework::Color pinColor, System::ArrayPtr<Microsoft::Xna::Framework::Color> colors, int32_t minFlagHeight, int32_t maxFlagHeight, int32_t minFlagLength, int32_t maxFlagLength, int32_t minSpace, int32_t maxSpace)
    : Component(true, true), ClothDroopAmount(0.6f), waveTimer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->To = to;
    this->colors = colors;
    this->lineColor = lineColor;
    this->pinColor = pinColor;
    this->waveTimer = Calc::NextFloat(Calc::Random) * 6.2831855f;
    this->highlights = System::MakeArray<Microsoft::Xna::Framework::Color>(colors->get_Length());
    for (int32_t i = 0; i < colors->get_Length(); i++)
    {
        this->highlights[i] = Microsoft::Xna::Framework::Color::Lerp(colors[i], Microsoft::Xna::Framework::Color::get_White(), 0.1f);
    }
    this->clothes = System::MakeArray<Celeste::Flagline::Cloth>(10);
    for (int32_t j = 0; j < this->clothes->get_Length(); j++)
    {
        this->clothes[j] = [&]{ auto tmp_0 = Flagline::Cloth(); tmp_0.Color = Calc::Random->Next(colors->get_Length()); tmp_0.Height = Calc::Random->Next(minFlagHeight, maxFlagHeight); tmp_0.Length = Calc::Random->Next(minFlagLength, maxFlagLength); tmp_0.Step = Calc::Random->Next(minSpace, maxSpace); return tmp_0; }();
    }
}

void Flagline::Update()
{
    this->waveTimer += Engine::get_DeltaTime();
    Monocle::Component::Update();
}

void Flagline::Render()
{
    Microsoft::Xna::Framework::Vector2 vector = (this->get_From().X < this->To.X) ? this->get_From() : this->To;
    Microsoft::Xna::Framework::Vector2 vector2 = (this->get_From().X < this->To.X) ? this->To : this->get_From();
    float num = (vector - vector2).Length();
    float num2 = num / 8.f;
    SimpleCurve simpleCurve(vector, vector2, (vector2 + vector) / 2.f + Microsoft::Xna::Framework::Vector2::get_UnitY() * (num2 + (float)System::Math::Sin((double)this->waveTimer) * num2 * 0.3f));
    Microsoft::Xna::Framework::Vector2 vector3 = vector;
    float num3 = 0.f;
    int32_t num4 = 0;
    bool flag = false;
    while (num3 < 1.f)
    {
        Flagline::Cloth cloth = this->clothes[num4 % this->clothes->get_Length()];
        num3 += (float)(flag ? cloth.Length : cloth.Step) / num;
        Microsoft::Xna::Framework::Vector2 point = simpleCurve.GetPoint(num3);
        Draw::Line(vector3, point, this->lineColor);
        if (num3 < 1.f && flag)
        {
            float num5 = (float)cloth.Length * this->ClothDroopAmount;
            SimpleCurve simpleCurve2(vector3, point, (vector3 + point) / 2.f + Microsoft::Xna::Framework::Vector2(0.f, num5 + (float)System::Math::Sin((double)(this->waveTimer * 2.f + num3)) * num5 * 0.4f));
            Microsoft::Xna::Framework::Vector2 vector4 = vector3;
            for (float num6 = 1.f; num6 <= (float)cloth.Length; num6 += 1.f)
            {
                Microsoft::Xna::Framework::Vector2 point2 = simpleCurve2.GetPoint(num6 / (float)cloth.Length);
                if (point2.X != vector4.X)
                {
                    Draw::Rect(vector4.X, vector4.Y, point2.X - vector4.X + 1.f, (float)cloth.Height, this->colors[cloth.Color]);
                    vector4 = point2;
                }
            }
            Draw::Rect(vector3.X, vector3.Y, 1.f, (float)cloth.Height, this->highlights[cloth.Color]);
            Draw::Rect(point.X, point.Y, 1.f, (float)cloth.Height, this->highlights[cloth.Color]);
            Draw::Rect(vector3.X, vector3.Y - 1.f, 1.f, 3.f, this->pinColor);
            Draw::Rect(point.X, point.Y - 1.f, 1.f, 3.f, this->pinColor);
            num4++;
        }
        vector3 = point;
        flag = !flag;
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Flagline::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::Flagline::To", this->To);
    result.Add("Celeste::Flagline::colors", this->colors);
    result.Add("Celeste::Flagline::highlights", this->highlights);
    result.Add("Celeste::Flagline::lineColor", this->lineColor);
    result.Add("Celeste::Flagline::pinColor", this->pinColor);
    result.Add("Celeste::Flagline::clothes", this->clothes);
}
#endif

} // namespace Celeste
