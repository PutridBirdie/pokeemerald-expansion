LilycoveCity_LilycoveMuseum_2F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, LilycoveCity_LilycoveMuseum_2F_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LilycoveCity_LilycoveMuseum_2F_OnFrame
	.byte 0

LilycoveCity_LilycoveMuseum_2F_OnLoad:
	setvar VAR_TEMP_3, 0
	goto_if_set FLAG_COOL_PAINTING_MADE, LilycoveCity_LilycoveMuseum_2F_EventScript_SetCoolPainting
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_CheckBeautyPainting
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_CheckBeautyPainting::
	goto_if_set FLAG_BEAUTY_PAINTING_MADE, LilycoveCity_LilycoveMuseum_2F_EventScript_SetBeautyPainting
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_CheckCutePainting
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_CheckCutePainting::
	goto_if_set FLAG_CUTE_PAINTING_MADE, LilycoveCity_LilycoveMuseum_2F_EventScript_SetCutePainting
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_CheckSmartPainting
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_CheckSmartPainting::
	goto_if_set FLAG_SMART_PAINTING_MADE, LilycoveCity_LilycoveMuseum_2F_EventScript_SetSmartPainting
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_CheckToughPainting
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_CheckToughPainting::
	goto_if_set FLAG_TOUGH_PAINTING_MADE, LilycoveCity_LilycoveMuseum_2F_EventScript_SetToughPainting
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_SetCoolPainting::
	setmetatile 10, 6, METATILE_LilycoveMuseum_Painting2_Left, TRUE
	setmetatile 11, 6, METATILE_LilycoveMuseum_Painting2_Right, TRUE
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_CheckBeautyPainting
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_SetBeautyPainting::
	setmetatile 18, 6, METATILE_LilycoveMuseum_Painting1_Left, TRUE
	setmetatile 19, 6, METATILE_LilycoveMuseum_Painting1_Right, TRUE
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_CheckCutePainting
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_SetCutePainting::
	setmetatile 14, 10, METATILE_LilycoveMuseum_Painting3_Left, TRUE
	setmetatile 15, 10, METATILE_LilycoveMuseum_Painting3_Right, TRUE
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_CheckSmartPainting
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_SetSmartPainting::
	setmetatile 6, 10, METATILE_LilycoveMuseum_Painting0_Left, TRUE
	setmetatile 7, 10, METATILE_LilycoveMuseum_Painting0_Right, TRUE
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_CheckToughPainting
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_SetToughPainting::
	setmetatile 2, 6, METATILE_LilycoveMuseum_Painting4_Left, TRUE
	setmetatile 3, 6, METATILE_LilycoveMuseum_Painting4_Right, TRUE
	end

LilycoveCity_LilycoveMuseum_2F_OnFrame:
	map_script_2 VAR_LILYCOVE_MUSEUM_2F_STATE, 0, LilycoveCity_LilycoveMuseum_2F_EventScript_ShowExhibitHall
	map_script_2 VAR_TEMP_3, 0, LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarker
	.2byte 0

LilycoveCity_LilycoveMuseum_2F_EventScript_ShowExhibitHall::
	lockall
	applymovement LOCALID_MUSEUM_2F_CURATOR, Common_Movement_FacePlayer
	applymovement LOCALID_PLAYER, LilycoveCity_LilycoveMuseum_2F_Movement_PlayerWalkInPlaceLeft
	waitmovement 0
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_ThisIsExhibitHall, MSGBOX_SIGN
	applymovement LOCALID_MUSEUM_2F_CURATOR, LilycoveCity_LilycoveMuseum_2F_Movement_FaceExhibitHall
	waitmovement 0
	applymovement LOCALID_PLAYER, LilycoveCity_LilycoveMuseum_2F_Movement_FaceExhibitHall
	waitmovement 0
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_ExplainExhibitHall, MSGBOX_SIGN
	applymovement LOCALID_MUSEUM_2F_CURATOR, Common_Movement_FacePlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, LilycoveCity_LilycoveMuseum_2F_Movement_PlayerWalkInPlaceLeft
	waitmovement 0
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_PleaseObtainPaintingsForExhibit, MSGBOX_SIGN
#ifdef UBFIX
	setvar VAR_LILYCOVE_MUSEUM_2F_STATE, 1
#else
	copyvar VAR_LILYCOVE_MUSEUM_2F_STATE, 1, warn=FALSE
#endif
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_Movement_PlayerWalkInPlaceLeft:
	walk_in_place_faster_left
	step_end

LilycoveCity_LilycoveMuseum_2F_Movement_FaceExhibitHall:
	face_up
	delay_16
	step_end

LilycoveCity_LilycoveMuseum_2F_EventScript_Curator::
	lockall
	applymovement LOCALID_MUSEUM_2F_CURATOR, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_eq VAR_LILYCOVE_DONATION_QUEST, 1, LilycoveCity_LilycoveMuseum_2F_EventScript_DonationCheck
	goto_if_eq VAR_LILYCOVE_DONATION_QUEST, 2, LilycoveCity_LilycoveMuseum_2F_EventScript_DonationDone
	goto_if_eq VAR_LILYCOVE_DONATION_QUEST, 0, LilycoveCity_LilycoveMuseum_2F_EventScript_DonationOffer
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_CuratorVanilla

@ Vanilla painting-exhibit flow, unchanged. The lockall and the
@ FacePlayer above have already run when this is reached.
LilycoveCity_LilycoveMuseum_2F_EventScript_CuratorVanilla::
	goto_if_set FLAG_RECEIVED_GLASS_ORNAMENT, LilycoveCity_LilycoveMuseum_2F_EventScript_ReceivedGlassOrnament
	specialvar VAR_0x8004, CountPlayerMuseumPaintings
	switch VAR_0x8004
	case 1, LilycoveCity_LilycoveMuseum_2F_EventScript_AddedPainting
	case 2, LilycoveCity_LilycoveMuseum_2F_EventScript_AddedPainting
	case 3, LilycoveCity_LilycoveMuseum_2F_EventScript_AddedPainting
	case 4, LilycoveCity_LilycoveMuseum_2F_EventScript_AddedPainting
	case 5, LilycoveCity_LilycoveMuseum_2F_EventScript_ThankPlayer
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_WishToFillExhibit, MSGBOX_NPC
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_AddedPainting::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_ThanksAddedNewPainting, MSGBOX_NPC
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_ThankPlayer::
	applymovement LOCALID_MUSEUM_2F_CURATOR, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_ItsYouPlayer, MSGBOX_DEFAULT
	applymovement LOCALID_MUSEUM_2F_CURATOR, LilycoveCity_LilycoveMuseum_2F_Movement_FaceExhibitHall
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_PaintingsAttractedMoreGuests, MSGBOX_DEFAULT
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_GiveGlassOrnament
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_GiveGlassOrnament::
	applymovement LOCALID_MUSEUM_2F_CURATOR, Common_Movement_FacePlayer
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_TokenOfGratitude, MSGBOX_DEFAULT
	givedecoration DECOR_GLASS_ORNAMENT
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_LilycoveMuseum_2F_EventScript_NoRoomForGlassOrnament
	setflag FLAG_RECEIVED_GLASS_ORNAMENT
	closemessage
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_NoRoomForGlassOrnament::
	call Common_EventScript_NoRoomForDecor
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_KeepThisForYou, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_ReceivedGlassOrnament::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_HonorToHaveYouVisit, MSGBOX_NPC
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_CutePainting::
	lockall
	goto_if_set FLAG_CUTE_PAINTING_MADE, LilycoveCity_LilycoveMuseum_2F_EventScript_ShowCutePainting
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_ItsPinkPictureFrame, MSGBOX_SIGN
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_ToughPainting::
	lockall
	goto_if_set FLAG_TOUGH_PAINTING_MADE, LilycoveCity_LilycoveMuseum_2F_EventScript_ShowToughPainting
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_ItsYellowPictureFrame, MSGBOX_SIGN
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_CoolPainting::
	lockall
	goto_if_set FLAG_COOL_PAINTING_MADE, LilycoveCity_LilycoveMuseum_2F_EventScript_ShowCoolPainting
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_ItsRedPictureFrame, MSGBOX_SIGN
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_BeautyPainting::
	lockall
	goto_if_set FLAG_BEAUTY_PAINTING_MADE, LilycoveCity_LilycoveMuseum_2F_EventScript_ShowBeautyPainting
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_ItsBluePictureFrame, MSGBOX_SIGN
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_SmartPainting::
	lockall
	goto_if_set FLAG_SMART_PAINTING_MADE, LilycoveCity_LilycoveMuseum_2F_EventScript_ShowSmartPainting
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_ItsGreenPictureFrame, MSGBOX_SIGN
	end

@ Girl / ExpertM / RichBoy quest branches are defined with the
@ quest code below (donation hints); their vanilla lines are kept
@ there. Originals removed to avoid duplicate labels.

LilycoveCity_LilycoveMuseum_2F_EventScript_ShowCoolPainting::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_ItsPaintingOfPokemon, MSGBOX_SIGN
	fadescreen FADE_TO_BLACK
	showcontestpainting CONTEST_WINNER_MUSEUM_COOL
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_ShowBeautyPainting::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_ItsPaintingOfPokemon, MSGBOX_SIGN
	fadescreen FADE_TO_BLACK
	showcontestpainting CONTEST_WINNER_MUSEUM_BEAUTY
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_ShowCutePainting::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_ItsPaintingOfPokemon, MSGBOX_SIGN
	fadescreen FADE_TO_BLACK
	showcontestpainting CONTEST_WINNER_MUSEUM_CUTE
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_ShowSmartPainting::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_ItsPaintingOfPokemon, MSGBOX_SIGN
	fadescreen FADE_TO_BLACK
	showcontestpainting CONTEST_WINNER_MUSEUM_SMART
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_ShowToughPainting::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_ItsPaintingOfPokemon, MSGBOX_SIGN
	fadescreen FADE_TO_BLACK
	showcontestpainting CONTEST_WINNER_MUSEUM_TOUGH
	releaseall
	end

@ ===========================================================================
@ LILYCOVE STORY QUESTS (museum, 2nd floor is the hub for both)
@
@ QUEST 1 - THE ART AUCTION. Giver: the AUCTIONEER (new object, 2F
@ (12,8)). Rival bidder: STERLING the collector (new object, 2F
@ (16,8)). Chain, 6 states:
@   0 not offered
@   1 accepted - go downstairs and check the old painting on the
@     north wall (1F sign script, quest branch). Reading it sets 2.
@   2 verified - ready to bid. Two-round auction, YESNO only:
@     STERLING opens at Y800. Bid Y1,000 and he counters at Y1,500;
@     then bid Y1,800 (smart) or jump to Y2,500 (overpay). Or jump
@     straight to Y2,500 from the Y1,000 prompt. His cap is Y1,500 -
@     the player discovers it by playing, never by being told.
@     Money is only CHECKED at each bid, never taken until the
@     battle is won (so a loss never strands paid money).
@   3 bid won, rival battle pending (STERLING: TRAINER_LILYCOVE_
@     RIVAL_COLLECTOR). Win the battle to pay and keep the lot.
@     A loss whites out as normal and the var stays 3; talking to
@     the auctioneer again re-checks money and re-fights (the
@     trainer flag is cleared before every battle, Dewford style).
@   4 battle won, sale revealed - the board already sold the
@     painting privately to an anonymous buyer. Investigate: ask the
@     three flag-0 regulars on the ground floor (Greeter, Artist1,
@     SchoolKidM - each sets one FLAG_LILYCOVE_AUCTION_CLUE_*).
@   5 done.
@ FLAG_LILYCOVE_AUCTION_OVERPAID is set on a Y2,500 win and picks
@ the smaller reward at the finale. Rewards: smart bid (Y1,800) =
@ 1 UNCOMMON TOKEN + 2 COMMON TOKENS; overpay (Y2,500) = 2 COMMON
@ TOKENS. Bag checks run before any money is taken and before the
@ closing dialogue; take-aways (removemoney) run before the
@ confession scene.
@ The painting shows an eclipse, and the anonymous buyer is the
@ Eclipse "buyer" thread: the villains succeed sometimes - the
@ player wins the bidding war and still loses the painting.
@
@ QUEST 2 - THE MUSEUM DONATION. Giver: the 2F CURATOR (vanilla
@ object; the dispatcher above branches around the vanilla
@ painting flow). States: 0 not offered, 1 active, 2 done.
@ Show a hatched BAGON (SPECIES_BAGON) - it stays yours. The
@ Bagon egg is sold in the Oldale Mart, so the quest is always
@ completable; the three 2F regulars (Girl, ExpertM, RichBoy) give
@ one-box hints while the quest is active. Hand-in is a staged
@ showing: curator "!", the regulars (if present) "!" too, BAGON
@ cry + picture, then a gender-branched May/Brendan gossip line.
@ Reward: 2 UNCOMMON TOKENS. No Eclipse thread.
@
@ Vars/flags/trainers (finisher defines; do NOT define here):
@   VAR_LILYCOVE_AUCTION_QUEST   (0x413C) /
@     VAR_LILYCOVE_DONATION_QUEST (0x413D)
@   FLAG_LILYCOVE_AUCTION_CLUE_1 (Greeter, propose 0x272)
@   FLAG_LILYCOVE_AUCTION_CLUE_2 (Artist1, propose 0x273)
@   FLAG_LILYCOVE_AUCTION_CLUE_3 (SchoolKidM, propose 0x274)
@   FLAG_LILYCOVE_AUCTION_OVERPAID (propose 0x275)
@   TRAINER_LILYCOVE_RIVAL_COLLECTOR (1064)
@   LOCALID_MUSEUM_2F_AUCTIONEER 5 / LOCALID_MUSEUM_2F_RIVAL_
@     COLLECTOR 6 (appended 2F objects, map.json order)
@   LOCALID_MUSEUM_2F_GIRL 2 / LOCALID_MUSEUM_2F_EXPERT_M 3 /
@     LOCALID_MUSEUM_2F_RICH_BOY 4 (2F visitors, explicit
@     local_id added in map.json for the hand-in bubbles)
@ Dialogue rule: max 2 lines per page, \p after every 2 lines,
@ no em dashes inside .string blocks, lines <= 34 chars.
@ ===========================================================================

@ ---------------------------------------------------------------------
@ Quest marker: one OnFrame script, one-shot per entry (VAR_TEMP_3
@ set to 1 on the first line; reset in OnLoad above). "!" when a
@ quest can be offered, "?" when it is ready to hand in or finish.
@ addobject each bubbled NPC first (spawn-rect rule; both have
@ hide flag 0, so addobject cannot wrongly reveal anyone).
@ Auction: "!" at 0, "?" at 2 (ready to bid) and 3 (battle
@ pending), "?" at 4 only once all three clues are gathered.
@ Donation: "!" at 0, "?" at 1 only with a hatched BAGON in party.
@ ---------------------------------------------------------------------
LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	addobject LOCALID_MUSEUM_2F_CURATOR
	addobject LOCALID_MUSEUM_2F_AUCTIONEER
	goto_if_eq VAR_LILYCOVE_AUCTION_QUEST, 0, LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerAuctionExclaim
	goto_if_eq VAR_LILYCOVE_AUCTION_QUEST, 2, LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerAuctionQuestion
	goto_if_eq VAR_LILYCOVE_AUCTION_QUEST, 3, LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerAuctionQuestion
	goto_if_eq VAR_LILYCOVE_AUCTION_QUEST, 4, LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerAuctionClueCheck
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerDonation

LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerAuctionExclaim::
	applymovement LOCALID_MUSEUM_2F_AUCTIONEER, Common_Movement_ExclamationMark
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerDonation

LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerAuctionQuestion::
	applymovement LOCALID_MUSEUM_2F_AUCTIONEER, Common_Movement_QuestionMark
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerDonation

LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerAuctionClueCheck::
	goto_if_unset FLAG_LILYCOVE_AUCTION_CLUE_1, LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerDonation
	goto_if_unset FLAG_LILYCOVE_AUCTION_CLUE_2, LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerDonation
	goto_if_unset FLAG_LILYCOVE_AUCTION_CLUE_3, LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerDonation
	applymovement LOCALID_MUSEUM_2F_AUCTIONEER, Common_Movement_QuestionMark
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerDonation

LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerDonation::
	goto_if_eq VAR_LILYCOVE_DONATION_QUEST, 0, LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerDonationExclaim
	goto_if_eq VAR_LILYCOVE_DONATION_QUEST, 1, LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerDonationCheck
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerEnd

LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerDonationExclaim::
	applymovement LOCALID_MUSEUM_2F_CURATOR, Common_Movement_ExclamationMark
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerEnd

LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerDonationCheck::
	setvar VAR_0x8004, SPECIES_BAGON
	specialvar VAR_RESULT, CheckPartyHasSpeciesMon
	goto_if_eq VAR_RESULT, TRUE, LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerDonationQuestion
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerEnd

LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerDonationQuestion::
	applymovement LOCALID_MUSEUM_2F_CURATOR, Common_Movement_QuestionMark
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerEnd

LilycoveCity_LilycoveMuseum_2F_EventScript_QuestMarkerEnd::
	end

@ ---------------------------------------------------------------------
@ QUEST 1 - THE ART AUCTION
@ ---------------------------------------------------------------------
LilycoveCity_LilycoveMuseum_2F_EventScript_Auctioneer::
	lockall
	applymovement LOCALID_MUSEUM_2F_AUCTIONEER, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_eq VAR_LILYCOVE_AUCTION_QUEST, 1, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionVerifyReminder
	goto_if_eq VAR_LILYCOVE_AUCTION_QUEST, 2, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionBid
	goto_if_eq VAR_LILYCOVE_AUCTION_QUEST, 3, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRematch
	goto_if_eq VAR_LILYCOVE_AUCTION_QUEST, 4, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionInvestigate
	goto_if_eq VAR_LILYCOVE_AUCTION_QUEST, 5, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionDone
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionOffer, MSGBOX_DEFAULT
	closemessage
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionDecline
	setvar VAR_LILYCOVE_AUCTION_QUEST, 1
	clearflag FLAG_LILYCOVE_AUCTION_OVERPAID
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionAccepted, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionVerifyReminder::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionVerifyReminder, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionDecline::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionDecline, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionDone::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionDone, MSGBOX_DEFAULT
	releaseall
	end

@ State 2: the bidding. STERLING walks in from his spot (16,8)
@ to (15,8) and opens at Y800. The money box stays up for the
@ whole bidding and is hidden on every exit path below.
LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionBid::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionBidAgain, MSGBOX_DEFAULT
	closemessage
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRivalApproach

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRivalApproach::
	applymovement LOCALID_MUSEUM_2F_RIVAL_COLLECTOR, LilycoveCity_LilycoveMuseum_2F_Movement_RivalCollectorApproach
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_MUSEUM_2F_RIVAL_COLLECTOR, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MUSEUM_2F_RIVAL_COLLECTOR, Common_Movement_Delay48
	waitmovement 0
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_RivalCollectorOpen, MSGBOX_DEFAULT
	closemessage
	showmoneybox 0, 0
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionBid1000, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionBid1000Yes
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionBid2500First, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionBid2500Yes
	hidemoneybox
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionWalkAway, MSGBOX_DEFAULT
	closemessage
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRivalReturns

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionBid1000Yes::
	checkmoney 1000
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionNoMoney
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_RivalCollectorCounter, MSGBOX_DEFAULT
	closemessage
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionBid1800, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionBid1800Yes
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionBid2500Jump, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionBid2500Yes
	hidemoneybox
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionWalkAway, MSGBOX_DEFAULT
	closemessage
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRivalReturns

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionBid1800Yes::
	checkmoney 1800
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionNoMoney
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionNoRoom
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionNoRoom
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionWinCheap

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionBid2500Yes::
	checkmoney 2500
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionNoMoney
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionNoRoom
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionWinPricey

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionNoMoney::
	hidemoneybox
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionNoMoney, MSGBOX_DEFAULT
	closemessage
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRivalReturns

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionNoRoom::
	hidemoneybox
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionNoRoom, MSGBOX_DEFAULT
	closemessage
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRivalReturns

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRivalReturns::
	applymovement LOCALID_MUSEUM_2F_RIVAL_COLLECTOR, LilycoveCity_LilycoveMuseum_2F_Movement_RivalCollectorReturn
	waitmovement 0
	releaseall
	end

@ A bid is won. The rival reacts, then demands the battle that
@ decides it. The money is still untouched here.
LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionWinCheap::
	hidemoneybox
	setvar VAR_LILYCOVE_AUCTION_QUEST, 3
	playse SE_PIN
	applymovement LOCALID_MUSEUM_2F_RIVAL_COLLECTOR, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MUSEUM_2F_RIVAL_COLLECTOR, Common_Movement_Delay48
	waitmovement 0
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_RivalOutbidCheap, MSGBOX_DEFAULT
	closemessage
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionBattle

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionWinPricey::
	hidemoneybox
	setflag FLAG_LILYCOVE_AUCTION_OVERPAID
	setvar VAR_LILYCOVE_AUCTION_QUEST, 3
	playse SE_PIN
	applymovement LOCALID_MUSEUM_2F_RIVAL_COLLECTOR, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MUSEUM_2F_RIVAL_COLLECTOR, Common_Movement_Delay48
	waitmovement 0
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_RivalOutbidPricey, MSGBOX_DEFAULT
	closemessage
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionBattle

@ Cutscene battle (Dewford gauntlet pattern): set VAR_LAST_TALKED
@ and use trainerbattle_object. The script continues inline after
@ a win; a loss whites out and the var stays 3.
LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionBattle::
	cleartrainerflag TRAINER_LILYCOVE_RIVAL_COLLECTOR
	setvar VAR_LAST_TALKED, LOCALID_MUSEUM_2F_RIVAL_COLLECTOR
	trainerbattle_object LOCALID_MUSEUM_2F_RIVAL_COLLECTOR, TRAINER_LILYCOVE_RIVAL_COLLECTOR, LilycoveCity_LilycoveMuseum_2F_Text_RivalBattleIntro, LilycoveCity_LilycoveMuseum_2F_Text_RivalBattleDefeat
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionPayAndConfess

@ Battle won: pay the winning bid, then the sale is revealed.
LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionPayAndConfess::
	goto_if_set FLAG_LILYCOVE_AUCTION_OVERPAID, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionPayPricey
	removemoney 1800
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionConfess

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionPayPricey::
	removemoney 2500
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionConfess

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionConfess::
	applymovement LOCALID_MUSEUM_2F_RIVAL_COLLECTOR, LilycoveCity_LilycoveMuseum_2F_Movement_RivalCollectorReturn
	waitmovement 0
	applymovement LOCALID_MUSEUM_2F_AUCTIONEER, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionConfession, MSGBOX_DEFAULT
	closemessage
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionInvestigate, MSGBOX_DEFAULT
	setvar VAR_LILYCOVE_AUCTION_QUEST, 4
	releaseall
	end

@ State 3: bid won, battle still pending (lost the first fight).
@ Re-check money and bag, then STERLING walks in again.
LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRematch::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionRematch, MSGBOX_DEFAULT
	closemessage
	goto_if_set FLAG_LILYCOVE_AUCTION_OVERPAID, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRematchPricey
	checkmoney 1800
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRematchNoMoney
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRematchNoRoom
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRematchNoRoom
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRematchApproach

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRematchPricey::
	checkmoney 2500
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRematchNoMoney
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRematchNoRoom
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRematchApproach

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRematchNoMoney::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionNoMoney, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRematchNoRoom::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionNoRoom, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionRematchApproach::
	applymovement LOCALID_MUSEUM_2F_RIVAL_COLLECTOR, LilycoveCity_LilycoveMuseum_2F_Movement_RivalCollectorApproach
	waitmovement 0
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionBattle

@ State 4: the investigation. The finale only opens once all
@ three ground-floor clues are gathered.
LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionInvestigate::
	goto_if_unset FLAG_LILYCOVE_AUCTION_CLUE_1, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionInvestigateReminder
	goto_if_unset FLAG_LILYCOVE_AUCTION_CLUE_2, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionInvestigateReminder
	goto_if_unset FLAG_LILYCOVE_AUCTION_CLUE_3, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionInvestigateReminder
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionFinale

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionInvestigateReminder::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionInvestigateReminder, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionFinale::
	goto_if_set FLAG_LILYCOVE_AUCTION_OVERPAID, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionFinalePricey
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionFinaleNoRoom
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionFinaleNoRoom
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionFinale, MSGBOX_DEFAULT
	closemessage
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionRewardCheap, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_LILYCOVE_AUCTION_QUEST, 5
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionFinalePricey::
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionFinaleNoRoom
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionFinale, MSGBOX_DEFAULT
	closemessage
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionRewardPricey, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_LILYCOVE_AUCTION_QUEST, 5
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_AuctionFinaleNoRoom::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_AuctionNoRoom, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_Movement_RivalCollectorApproach:
	walk_left
	face_left
	step_end

LilycoveCity_LilycoveMuseum_2F_Movement_RivalCollectorReturn:
	walk_fast_right
	face_left
	step_end

@ STERLING, the rival collector, talked to directly.
LilycoveCity_LilycoveMuseum_2F_EventScript_RivalCollector::
	lock
	faceplayer
	goto_if_eq VAR_LILYCOVE_AUCTION_QUEST, 3, LilycoveCity_LilycoveMuseum_2F_EventScript_RivalBattlePending
	goto_if_eq VAR_LILYCOVE_AUCTION_QUEST, 4, LilycoveCity_LilycoveMuseum_2F_EventScript_RivalDone
	goto_if_eq VAR_LILYCOVE_AUCTION_QUEST, 5, LilycoveCity_LilycoveMuseum_2F_EventScript_RivalDone
	goto_if_eq VAR_LILYCOVE_AUCTION_QUEST, 1, LilycoveCity_LilycoveMuseum_2F_EventScript_RivalActive
	goto_if_eq VAR_LILYCOVE_AUCTION_QUEST, 2, LilycoveCity_LilycoveMuseum_2F_EventScript_RivalActive
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_RivalCollector, MSGBOX_DEFAULT
	release
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_RivalActive::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_RivalCollectorActive, MSGBOX_DEFAULT
	release
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_RivalBattlePending::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_RivalBattlePending, MSGBOX_DEFAULT
	release
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_RivalDone::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_RivalCollectorDone, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------
@ QUEST 2 - THE MUSEUM DONATION (curator dispatcher is above)
@ ---------------------------------------------------------------------
LilycoveCity_LilycoveMuseum_2F_EventScript_DonationOffer::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_DonationOffer, MSGBOX_DEFAULT
	closemessage
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_DonationOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LilycoveCity_LilycoveMuseum_2F_EventScript_DonationDecline
	setvar VAR_LILYCOVE_DONATION_QUEST, 1
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_DonationAccepted, MSGBOX_DEFAULT
	closemessage
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_DonationCheck

LilycoveCity_LilycoveMuseum_2F_EventScript_DonationDecline::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_DonationDecline, MSGBOX_DEFAULT
	closemessage
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_CuratorVanilla

LilycoveCity_LilycoveMuseum_2F_EventScript_DonationCheck::
	setvar VAR_0x8004, SPECIES_BAGON
	specialvar VAR_RESULT, CheckPartyHasSpeciesMon
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_LilycoveMuseum_2F_EventScript_DonationReminder
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_DonationHandIn

LilycoveCity_LilycoveMuseum_2F_EventScript_DonationReminder::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_DonationReminder, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_DonationDone::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_DonationDone, MSGBOX_DEFAULT
	closemessage
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_CuratorVanilla

@ The showing. Bag space first, then the staged scene: the
@ curator "!"s, the regulars (only if their hide flags are clear
@ - addobject is only safe then) "!" too, then the BAGON cry and
@ picture, then the gender-branched rival gossip line.
LilycoveCity_LilycoveMuseum_2F_EventScript_DonationHandIn::
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_LilycoveMuseum_2F_EventScript_DonationNoRoom
	playse SE_PIN
	applymovement LOCALID_MUSEUM_2F_CURATOR, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MUSEUM_2F_CURATOR, Common_Movement_Delay48
	waitmovement 0
	goto_if_set FLAG_HIDE_LILYCOVE_MUSEUM_PATRON_2, LilycoveCity_LilycoveMuseum_2F_EventScript_DonationHandInTourists
	addobject LOCALID_MUSEUM_2F_GIRL
	playse SE_PIN
	applymovement LOCALID_MUSEUM_2F_GIRL, Common_Movement_ExclamationMark
	waitmovement 0
LilycoveCity_LilycoveMuseum_2F_EventScript_DonationHandInTourists::
	goto_if_set FLAG_HIDE_LILYCOVE_MUSEUM_TOURISTS, LilycoveCity_LilycoveMuseum_2F_EventScript_DonationHandInShow
	addobject LOCALID_MUSEUM_2F_EXPERT_M
	addobject LOCALID_MUSEUM_2F_RICH_BOY
	playse SE_PIN
	applymovement LOCALID_MUSEUM_2F_EXPERT_M, Common_Movement_ExclamationMark
	applymovement LOCALID_MUSEUM_2F_RICH_BOY, Common_Movement_ExclamationMark
	waitmovement 0
LilycoveCity_LilycoveMuseum_2F_EventScript_DonationHandInShow::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_DonationShow, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_BAGON, CRY_MODE_ENCOUNTER
	waitmoncry
	showmonpic SPECIES_BAGON, 10, 3
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_DonationReaction, MSGBOX_DEFAULT
	hidemonpic
	closemessage
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, LilycoveCity_LilycoveMuseum_2F_EventScript_DonationRivalMay
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_DonationRivalBrendan

LilycoveCity_LilycoveMuseum_2F_EventScript_DonationRivalMay::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_DonationRivalMay, MSGBOX_DEFAULT
	closemessage
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_DonationReward

LilycoveCity_LilycoveMuseum_2F_EventScript_DonationRivalBrendan::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_DonationRivalBrendan, MSGBOX_DEFAULT
	closemessage
	goto LilycoveCity_LilycoveMuseum_2F_EventScript_DonationReward

LilycoveCity_LilycoveMuseum_2F_EventScript_DonationReward::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_DonationReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	setvar VAR_LILYCOVE_DONATION_QUEST, 2
	releaseall
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_DonationNoRoom::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_DonationNoRoom, MSGBOX_DEFAULT
	releaseall
	end

@ The 2F regulars. While the donation is active each gives one
@ one-box hint about where a BAGON egg can be found. Otherwise
@ their vanilla lines are untouched.
LilycoveCity_LilycoveMuseum_2F_EventScript_Girl::
	goto_if_eq VAR_LILYCOVE_DONATION_QUEST, 1, LilycoveCity_LilycoveMuseum_2F_EventScript_GirlDonationHint
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_NewPaintingsSurprisedMe, MSGBOX_NPC
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_GirlDonationHint::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_GirlDonationHint, MSGBOX_NPC
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_ExpertM::
	goto_if_eq VAR_LILYCOVE_DONATION_QUEST, 1, LilycoveCity_LilycoveMuseum_2F_EventScript_ExpertMDonationHint
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_NewPaintingsRatherAmusing, MSGBOX_NPC
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_ExpertMDonationHint::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_ExpertMDonationHint, MSGBOX_NPC
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_RichBoy::
	goto_if_eq VAR_LILYCOVE_DONATION_QUEST, 1, LilycoveCity_LilycoveMuseum_2F_EventScript_RichBoyDonationHint
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_ThesePaintingsOfYourPokemon, MSGBOX_NPC
	end

LilycoveCity_LilycoveMuseum_2F_EventScript_RichBoyDonationHint::
	msgbox LilycoveCity_LilycoveMuseum_2F_Text_RichBoyDonationHint, MSGBOX_NPC
	end

LilycoveCity_LilycoveMuseum_2F_Text_AuctionOffer:
	.string "One lot tonight, TRAINER.\p"
	.string "An old painting of a dark\n"
	.string "sun.\p"
	.string "A collector keeps\n"
	.string "outbidding us for it.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionOfferAsk:
	.string "Bid for the MUSEUM?\n"
	.string "The COLLECTOR opens at ¥800.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionDecline:
	.string "Pity. The COLLECTOR will\n"
	.string "love hearing that.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionAccepted:
	.string "Good! First, prove it is real.\p"
	.string "The painting hangs downstairs.\n"
	.string "The old one, north wall.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionVerifyReminder:
	.string "The old painting, downstairs.\n"
	.string "North wall. Check its corner.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionBidAgain:
	.string "Ready to bid? The COLLECTOR\n"
	.string "opens at ¥800.$"

LilycoveCity_LilycoveMuseum_2F_Text_RivalCollectorOpen:
	.string "¥800. And I will go higher.\n"
	.string "Much higher.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionBid1000:
	.string "Bid ¥1,000 for the\n"
	.string "painting?$"

LilycoveCity_LilycoveMuseum_2F_Text_RivalCollectorCounter:
	.string "¥1,500. I do not lose\n"
	.string "to children.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionBid1800:
	.string "Bid ¥1,800 for the\n"
	.string "painting?$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionBid2500Jump:
	.string "Jump to ¥2,500 instead?\n"
	.string "End it now.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionBid2500First:
	.string "Jump straight to ¥2,500?\n"
	.string "End it now.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionNoMoney:
	.string "You haven't the money.\n"
	.string "Come back when you do.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionNoRoom:
	.string "Your BAG is full.\n"
	.string "Make room, then bid.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionWalkAway:
	.string "The COLLECTOR smiles.\n"
	.string "He can wait.$"

LilycoveCity_LilycoveMuseum_2F_Text_RivalOutbidCheap:
	.string "¥1,800... My buyer caps\n"
	.string "me at ¥1,500!$"

LilycoveCity_LilycoveMuseum_2F_Text_RivalOutbidPricey:
	.string "¥2,500?! Over my cap!\n"
	.string "My buyer will hear of this!$"

LilycoveCity_LilycoveMuseum_2F_Text_RivalBattleIntro:
	.string "A battle, then. Beat me,\n"
	.string "and the lot is yours.$"

LilycoveCity_LilycoveMuseum_2F_Text_RivalBattleDefeat:
	.string "Take it. The painting\n"
	.string "was never the point.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionRematch:
	.string "The COLLECTOR waits.\n"
	.string "Win, and the lot is yours.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionConfession:
	.string "The board sold it already.\n"
	.string "A letter. Triple price. No name.\p"
	.string "The painting goes to a buyer\n"
	.string "nobody here knows.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionInvestigate:
	.string "Ask the regulars downstairs.\n"
	.string "Someone saw something.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionInvestigateReminder:
	.string "The regulars downstairs.\n"
	.string "Ask them all.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionFinale:
	.string "Not a collector. A buyer.\n"
	.string "One who never shows a face.\p"
	.string "The buyer wants the dark sun.\n"
	.string "Not the paint. Remember that.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionRewardCheap:
	.string "You did your part.\n"
	.string "Take these, with thanks.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionRewardPricey:
	.string "You won. But you paid too much.\n"
	.string "The house keeps its cut.$"

LilycoveCity_LilycoveMuseum_2F_Text_AuctionDone:
	.string "The painting is gone.\n"
	.string "Sold to a name we never got.$"

LilycoveCity_LilycoveMuseum_2F_Text_RivalCollector:
	.string "I collect rare things.\n"
	.string "That painting will be mine.$"

LilycoveCity_LilycoveMuseum_2F_Text_RivalCollectorActive:
	.string "My buyer pays whatever\n"
	.string "it takes. You can't keep up.$"

LilycoveCity_LilycoveMuseum_2F_Text_RivalBattlePending:
	.string "The battle decides it.\n"
	.string "Go on, then.$"

LilycoveCity_LilycoveMuseum_2F_Text_RivalCollectorDone:
	.string "My buyer does not forget.\n"
	.string "Neither do I.$"

LilycoveCity_LilycoveMuseum_2F_Text_DonationOffer:
	.string "Our living collection\n"
	.string "needs one rare star.\p"
	.string "A BAGON, hatched and healthy,\n"
	.string "would draw crowds.$"

LilycoveCity_LilycoveMuseum_2F_Text_DonationOfferAsk:
	.string "Will you show me one?\n"
	.string "It stays yours, I promise.$"

LilycoveCity_LilycoveMuseum_2F_Text_DonationDecline:
	.string "Ah. Well. The hall\n"
	.string "will wait, then.$"

LilycoveCity_LilycoveMuseum_2F_Text_DonationAccepted:
	.string "Wonderful! Ask the regulars\n"
	.string "up here. They know eggs.$"

LilycoveCity_LilycoveMuseum_2F_Text_DonationReminder:
	.string "No BAGON yet? The hall keeps\n"
	.string "a space for one.$"

LilycoveCity_LilycoveMuseum_2F_Text_DonationShow:
	.string "There it is! A BAGON!\n"
	.string "Let me look. Just a look.$"

LilycoveCity_LilycoveMuseum_2F_Text_DonationReaction:
	.string "Magnificent. The crowds\n"
	.string "will love this.$"

LilycoveCity_LilycoveMuseum_2F_Text_DonationRivalMay:
	.string "Odd. A girl named MAY asked\n"
	.string "after BAGON eggs here, too.$"

LilycoveCity_LilycoveMuseum_2F_Text_DonationRivalBrendan:
	.string "Odd. A boy named BRENDAN\n"
	.string "asked after BAGON eggs, too.$"

LilycoveCity_LilycoveMuseum_2F_Text_DonationReward:
	.string "Take these tokens, with our\n"
	.string "thanks. The hall owes you.$"

LilycoveCity_LilycoveMuseum_2F_Text_DonationNoRoom:
	.string "Your BAG is full.\n"
	.string "Make room, then return.$"

LilycoveCity_LilycoveMuseum_2F_Text_DonationDone:
	.string "The hall still talks about\n"
	.string "your BAGON.$"

LilycoveCity_LilycoveMuseum_2F_Text_GirlDonationHint:
	.string "I heard the MART in OLDALE\n"
	.string "sells BAGON eggs!$"

LilycoveCity_LilycoveMuseum_2F_Text_ExpertMDonationHint:
	.string "BAGON eggs? The OLDALE\n"
	.string "merchant sells them. Pricey.$"

LilycoveCity_LilycoveMuseum_2F_Text_RichBoyDonationHint:
	.string "I heard a buyer keeps\n"
	.string "buying up the BAGON eggs.$"

LilycoveCity_LilycoveMuseum_2F_Text_ThisIsExhibitHall:
	.string "This is our special exhibit hall.$"

LilycoveCity_LilycoveMuseum_2F_Text_ExplainExhibitHall:
	.string "As you can plainly see, there is not\n"
	.string "a single painting on exhibit.\p"
	.string "Here, I don't wish to exhibit works of\n"
	.string "so-called classical art.\p"
	.string "Such classical works you can see on\n"
	.string "our ground floor.\p"
	.string "I wish to exhibit work that is far\n"
	.string "different from the classics.\p"
	.string "Art, after all, is not restricted to old,\n"
	.string "famous works!\p"
	.string "This exhibit hall, I wish to fill it with…\p"
	.string "Modern and vibrant artworks of\n"
	.string "POKéMON seemingly ready to spring\l"
	.string "forth into glorious life!$"

LilycoveCity_LilycoveMuseum_2F_Text_PleaseObtainPaintingsForExhibit:
	.string "I beg your pardon. I didn't intend\n"
	.string "to monopolize the conversation.\p"
	.string "Now, as you are young, and yet\n"
	.string "obviously well traveled…\p"
	.string "You must encounter lively POKéMON\n"
	.string "and works of art depicting them.\p"
	.string "If you were to come across such\n"
	.string "a painting, may we ask you to obtain\l"
	.string "the artist's permission to exhibit\l"
	.string "it here?$"

LilycoveCity_LilycoveMuseum_2F_Text_WishToFillExhibit:
	.string "I wish to fill this exhibit hall with\n"
	.string "modern and vibrant paintings of\l"
	.string "POKéMON.$"

LilycoveCity_LilycoveMuseum_2F_Text_ThanksAddedNewPainting:
	.string "Thanks to you, we've added a new\n"
	.string "painting to our collection!\p"
	.string "I've heard it depicts your POKéMON.\n"
	.string "Truly magnificent!\p"
	.string "Thank you so very, very much!$"

LilycoveCity_LilycoveMuseum_2F_Text_ItsYouPlayer:
	.string "Ah! It's you!\n"
	.string "{PLAYER}!$"

LilycoveCity_LilycoveMuseum_2F_Text_PaintingsAttractedMoreGuests:
	.string "Isn't this marvelous?\n"
	.string "This collection of paintings!\p"
	.string "Each one of them flawless!\n"
	.string "None better than another!\p"
	.string "These paintings have attracted\n"
	.string "more guests to our ART MUSEUM.\p"
	.string "Sincerely, I thank you, {PLAYER}.\n"
	.string "This is my dream come true!$"

LilycoveCity_LilycoveMuseum_2F_Text_TokenOfGratitude:
	.string "This is merely a token of my gratitude.$"

LilycoveCity_LilycoveMuseum_2F_Text_KeepThisForYou:
	.string "I will keep this for you until we\n"
	.string "meet again.$"

LilycoveCity_LilycoveMuseum_2F_Text_HonorToHaveYouVisit:
	.string "Ah, so good to see you, {PLAYER}!\p"
	.string "It's an honor to have you visit us\n"
	.string "on your busy journeys.\p"
	.string "Please, relax and do enjoy your\n"
	.string "visit with us.$"

LilycoveCity_LilycoveMuseum_2F_Text_ItsPinkPictureFrame:
	.string "It's a picture frame with pink-colored\n"
	.string "adornments.$"

LilycoveCity_LilycoveMuseum_2F_Text_ItsYellowPictureFrame:
	.string "It's a picture frame with\n"
	.string "yellow-colored adornments.$"

LilycoveCity_LilycoveMuseum_2F_Text_ItsBluePictureFrame:
	.string "It's a picture frame with\n"
	.string "blue-colored adornments.$"

LilycoveCity_LilycoveMuseum_2F_Text_ItsRedPictureFrame:
	.string "It's a picture frame with\n"
	.string "red-colored adornments.$"

LilycoveCity_LilycoveMuseum_2F_Text_ItsGreenPictureFrame:
	.string "It's a picture frame with\n"
	.string "green-colored adornments.$"

LilycoveCity_LilycoveMuseum_2F_Text_ItsPaintingOfPokemon:
	.string "It's a painting of POKéMON.$"

LilycoveCity_LilycoveMuseum_2F_Text_NewPaintingsSurprisedMe:
	.string "I've been away awhile, so the new\n"
	.string "paintings up here surprised me.\p"
	.string "I wish someone would paint my POKéMON\n"
	.string "this pretty.$"

LilycoveCity_LilycoveMuseum_2F_Text_NewPaintingsRatherAmusing:
	.string "Well… So this is where they show\n"
	.string "the topical POKéMON paintings.\p"
	.string "I see, these new paintings are indeed\n"
	.string "rather amusing.$"

LilycoveCity_LilycoveMuseum_2F_Text_ThesePaintingsOfYourPokemon:
	.string "Wow, is that right?\n"
	.string "These paintings are of your POKéMON.\p"
	.string "Isn't that just the ultimate joy for\n"
	.string "a TRAINER?$"

