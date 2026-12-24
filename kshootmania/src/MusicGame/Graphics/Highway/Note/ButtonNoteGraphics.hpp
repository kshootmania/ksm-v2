#pragma once
#include "MusicGame/GameStatus.hpp"
#include "MusicGame/ViewStatus.hpp"
#include "MusicGame/PlayOption.hpp"
#include "MusicGame/Scroll/HighwayScroll.hpp"
#include "MusicGame/Graphics/Highway/HighwayRenderTexture.hpp"

namespace MusicGame::Graphics
{
	class ButtonNoteGraphics
	{
	private:
		const TiledTexture m_chipBTNoteTexture;
		const Texture m_longBTNoteTexture;
		const Texture m_longBTNoteStartTexture;

		const TiledTexture m_chipFXNoteTexture;
		const TiledTexture m_chipFXSENoteTexture;
		const Texture m_longFXNoteTexture;
		const Texture m_longFXNoteStartTexture;

		// レーン消失の範囲で使用するロングFXノーツのマスク(画像が無い場合は空)
		const Texture m_longFXNoteWipeMaskTexture;
		const Texture m_longFXNoteWipeMaskStartTexture;

		// キー音付きFXチップノーツのpulse(配置後のレーン基準)
		const std::array<HashSet<kson::Pulse>, kNumSRandomLanesSZ> m_fxChipKeySoundPulses;

		// レーン毎の最大ノーツ長
		const std::array<kson::RelPulse, kson::kNumBTLanesSZ> m_btMaxNoteLengths;
		const std::array<kson::RelPulse, kson::kNumFXLanesSZ> m_fxMaxNoteLengths;

		void drawChipNotesCommon(const kson::ChartData& chartData, const GameStatus& gameStatus, const ViewStatus& viewStatus, const PlayOption& playOption, const Scroll::HighwayScrollContext& highwayScrollContext, const RenderTexture& additiveTarget, const RenderTexture* wipeMaskTarget, bool isBT, BlendState mainBlend) const;

		void drawChipBTNotes(const kson::ChartData& chartData, const GameStatus& gameStatus, const ViewStatus& viewStatus, const PlayOption& playOption, const Scroll::HighwayScrollContext& highwayScrollContext, const HighwayRenderTexture& target) const;

		void drawChipFXNotes(const kson::ChartData& chartData, const GameStatus& gameStatus, const ViewStatus& viewStatus, const PlayOption& playOption, const Scroll::HighwayScrollContext& highwayScrollContext, const HighwayRenderTexture& target) const;

		void drawLongNotesCommon(const kson::ChartData& chartData, const GameStatus& gameStatus, const ViewStatus& viewStatus, const Scroll::HighwayScrollContext& highwayScrollContext, const RenderTexture& additiveTarget, const RenderTexture* invMultiplyTarget, bool isBT, BlendState mainBlend) const;

		void drawLongBTNotes(const kson::ChartData& chartData, const GameStatus& gameStatus, const ViewStatus& viewStatus, const Scroll::HighwayScrollContext& highwayScrollContext, const HighwayRenderTexture& target) const;

		void drawLongFXNotes(const kson::ChartData& chartData, const GameStatus& gameStatus, const ViewStatus& viewStatus, const Scroll::HighwayScrollContext& highwayScrollContext, const HighwayRenderTexture& target) const;

	public:
		explicit ButtonNoteGraphics(const kson::ChartData& chartData, const std::array<HashSet<kson::Pulse>, kNumSRandomLanesSZ>& fxChipKeySoundPulses);

		void draw(const kson::ChartData& chartData, const GameStatus& gameStatus, const ViewStatus& viewStatus, const PlayOption& playOption, const Scroll::HighwayScrollContext& highwayScrollContext, const HighwayRenderTexture& target) const;

		/// @brief 色反転後に合成するFXノーツを別のテクスチャに描画する。
		void drawWithSeparateFX(const kson::ChartData& chartData, const GameStatus& gameStatus, const ViewStatus& viewStatus, const PlayOption& playOption, const Scroll::HighwayScrollContext& highwayScrollContext, const HighwayRenderTexture& target, const RenderTexture& fxTarget) const;
	};
}
