// A*探索アルゴリズムの計算
Function a_star(fromPointAgt As Agt, toPointAgt As Agt) As String
{
	Dim pointAgtSet As AgtSet, pointAgt As Agt
	Dim openPointAgtSet As AgtSet, closePointAgtSet As AgtSet
	Dim targetPointAgt As Agt, nearPointAgt As Agt
	Dim f_dash As Double
	Dim oneParentPointAgt As Agt
	Dim rtnValue As String
	
	rtnValue = ""
	
	If CInt(fromPointAgt) == CInt(toPointAgt) Then
		// 同一Pointのときは""を返す
	Else
		// 変数の初期化
		MakeAgtSet(pointAgtSet, Universe.Map.Point)
		For Each pointAgt In pointAgtSet
			pointAgt.g = 0
			pointAgt.f = 0
			pointAgt.ParentPointAgt = pointAgt
		Next pointAgt

		// スタートノードをOpenリストに追加
		AddAgt(openPointAgtSet, fromPointAgt)
		fromPointAgt.ParentPointAgt = fromPointAgt
		fromPointAgt.g = 0
		fromPointAgt.f = get_distance(fromPointAgt, toPointAgt)

		Do While(1)
			// エラーチェック
			If CountAgtSet(openPointAgtSet) == 0 Then
				Break
			End If
			
			// Openリストで最小コストを持つtargetPointAgtを取得
			SortAgtSet(openPointAgtSet, "f", True)
			targetPointAgt = GetAgt(openPointAgtSet, 0)
			DelAgtSet2(openPointAgtSet, targetPointAgt)
			AddAgt(closePointAgtSet, targetPointAgt)
					
			If CInt(targetPointAgt) == CInt(toPointAgt) Then
				// ゴールの場合
				Break
			End If

			// 隣接しているPointに対して処理
			For Each nearPointAgt In targetPointAgt.NearAgtSet
				// f_dashの計算
				nearPointAgt.g = targetPointAgt.g + get_distance(targetPointAgt, nearPointAgt)
				f_dash = nearPointAgt.g + get_distance(nearPointAgt, toPointAgt)
				 
				If (GetAgtEntry(openPointAgtSet, nearPointAgt) == -1) And (GetAgtEntry(closePointAgtSet, nearPointAgt) == -1) Then
					// 対応1：新規Pointの場合
					nearPointAgt.f = f_dash
					nearPointAgt.ParentPointAgt = targetPointAgt
					AddAgt(openPointAgtSet, nearPointAgt)
				ElseIf GetAgtEntry(openPointAgtSet, nearPointAgt) > -1 Then
					If f_dash < nearPointAgt.f Then		
						// 対応2：新規Pointの場合
						nearPointAgt.f = f_dash
						nearPointAgt.ParentPointAgt = targetPointAgt
					End If
				ElseIf GetAgtEntry(closePointAgtSet, nearPointAgt) > -1 Then
					If f_dash < nearPointAgt.f Then		
						// 対応3
						nearPointAgt.f = f_dash
						DelAgtSet2(closePointAgtSet, nearPointAgt)
						AddAgt(openPointAgtSet, nearPointAgt)
						nearPointAgt.ParentPointAgt = targetPointAgt
					End If
				End If
			Next pointAgt
		Loop

		// 経路の生成
		Do While(1)
			If CInt(targetPointAgt) == CInt(fromPointAgt) Then
				Break
			ElseIf Len(rtnValue) == 0 Then
				rtnValue = CStr(targetPointAgt.ID)
			Else
				oneParentPointAgt = targetPointAgt.ParentPointAgt
				rtnValue = CStr(oneParentPointAgt.ID) & "," & rtnValue
				targetPointAgt = targetPointAgt.ParentPointAgt
			End If
		Loop
	End If
	
	// 目的地に到達できない場合はクリア
	If CInt(GetToken(rtnValue, CountToken(rtnValue) - 1)) <> toPointAgt.ID Then
		rtnValue = ""
	End If
	
	Return(rtnValue)
}

// 2つのPoint間の距離取得
Function get_distance(fromPointAgt As Agt, toPointAgt As Agt) As Double
{
	Return(MeasureDistance(fromPointAgt.X, fromPointAgt.Y, toPointAgt.X, toPointAgt.Y, Universe.Map))
}

// 逆方向のリンクを設定
Sub set_reverse_link()
{
	Dim linkAgtSet As AgtSet, linkAgt As Agt
	Dim newLinkAgt As Agt
	Dim onePointAgt As Agt, twoPointAgt As Agt
	
	// Pointにリンクするエージェントを登録
	MakeAgtSet(linkAgtSet, Universe.Link)
	For Each linkAgt In linkAgtSet
		onePointAgt = linkAgt.Begin_Agt
		twoPointAgt = linkAgt.End_Agt
		newLinkAgt = CreateAgt(Universe.Link)
		newLinkAgt.Begin_Agt = twoPointAgt
		newLinkAgt.End_Agt = onePointAgt
	Next linkAgt
}

// Pointにリンクするエージェントを登録
Sub set_near_point()
{
	Dim pointAgtSet As AgtSet, pointAgt As Agt
	Dim linkAgtSet As AgtSet, linkAgt As Agt
	Dim onePointAgt As Agt, twoPointAgt As Agt
	
	// Pointにリンクするエージェントをクリア
	MakeAgtSet(pointAgtSet, Universe.Map.Point)
	For Each pointAgt In pointAgtSet
		ClearAgtSet(pointAgt.NearAgtSet)
	Next pointAgt
	
	// Pointにリンクするエージェントを登録
	MakeAgtSet(linkAgtSet, Universe.Link)
	For Each linkAgt In linkAgtSet
		onePointAgt = linkAgt.Begin_Agt
		twoPointAgt = linkAgt.End_Agt
		AddAgt(onePointAgt.NearAgtSet, twoPointAgt)
	Next linkAgt
}

// A*探索アルゴリズムで求められるPoint間の距離
Function a_star_distance(fromPointAgt As Agt, toPointAgt As Agt) As Double
{
	Dim oneRouteArray As String 
	Dim beginPointAgt As Agt, endPointAgt As Agt
	Dim d As Double
	Dim i As Integer
	Dim rtnValue As Double

	rtnValue = 0.0
	
	oneRouteArray = a_star(fromPointAgt, toPointAgt)

	If CountToken(oneRouteArray) >= 2 Then
		For i=0 To CountToken(oneRouteArray) -2
			beginPointAgt = Universe.Map.Point(CInt(GetToken(oneRouteArray, i)))
			endPointAgt = Universe.Map.Point(CInt(GetToken(oneRouteArray, i + 1)))
		
			If 	beginPointAgt.ID <> endPointAgt.ID Then
				// 同一Pointではない場合
				rtnValue = rtnValue + Sqr((endPointAgt.X - beginPointAgt.X)^2 + (endPointAgt.Y - beginPointAgt.Y)^2)
			End If
		Next i
	End If

	Return(rtnValue)
}

// 2つのPoint間のリンクを切断
Sub cut_link(fromPointAgt As Agt, toPointAgt As Agt)
{
	Dim linkAgtSet As AgtSet, linkAgt As Agt
	Dim cutLinkAgtSet As AgtSet
	
	ClearAgtSet(cutLinkAgtSet)
	
	// 順方向
	MakeAgtSet(linkAgtSet, Universe.Link)
	For Each linkAgt In linkAgtSet
		If linkAgt.Begin_Agt == fromPointAgt And linkAgt.End_Agt == toPointAgt Then
			AddAgt(cutLinkAgtSet, linkAgt)
		End If
	Next linkAgt
	
	// 逆方向
	MakeAgtSet(linkAgtSet, Universe.Link)
	For Each linkAgt In linkAgtSet
		If linkAgt.Begin_Agt == toPointAgt And linkAgt.End_Agt == fromPointAgt Then
			AddAgt(cutLinkAgtSet, linkAgt)
		End If
	Next linkAgt
	
	// linkAgtを削除
	Do While(True)
		If CountAgtSet(cutLinkAgtSet) > 0 Then
			linkAgt = GetAgt(cutLinkAgtSet, 0)
			TerminateAgt(linkAgt)
		Else
			Break
		End If
	Loop
	
	// リンクするPointを格納する
	set_near_point()
}

// 2つのPoint間のリンクを確認
// 　返り値：True 接続している 、False 接続していない
Function check_link(fromPointAgt As Agt, toPointAgt As Agt) As Boolean
{
	Dim linkAgtSet As AgtSet, linkAgt As Agt
	Dim rtnValue As Boolean

	rtnValue = False

	MakeAgtSet(linkAgtSet, Universe.Link)
	For Each linkAgt In linkAgtSet
		If linkAgt.Begin_Agt == fromPointAgt And linkAgt.End_Agt == toPointAgt Then
			rtnValue = True
			Break
		End If
	Next linkAgt

	Return(rtnValue)
}

// 2つのPoint間のリンクを取得
// 　返り値：リンクID（接続していない場合は-1）
Function get_link(fromPointAgt As Agt, toPointAgt As Agt) As Integer
{
	Dim linkAgtSet As AgtSet, linkAgt As Agt
	Dim rtnValue As Integer

	rtnValue = -1

	MakeAgtSet(linkAgtSet, Universe.Link)
	For Each linkAgt In linkAgtSet
		If linkAgt.Begin_Agt == fromPointAgt And linkAgt.End_Agt == toPointAgt Then
			rtnValue = linkAgt.ID
			Break
		End If
	Next linkAgt

	Return(rtnValue)
}

// A*探索アルゴリズムの計算（PointIDで検索）
Function a_star_id(fromPointID As Integer, toPointID As Integer) As String
{
	Dim fromPointAgt As Agt, toPointAgt As Agt
	
	fromPointAgt = Universe.Map.Point(fromPointID)
	toPointAgt = Universe.Map.Point(toPointID)

	Return(a_star(fromPointAgt, toPointAgt))
}

// A*探索アルゴリズムの計算（PointIDで検索、複数の目的地のうち最も近い目的地の経路を探索）
Function a_star_id_array(fromPointID As Integer, toPointIDArray As String) As String
{
	Dim targetPointID As Integer, minDistance As Double, tmpDistance As Double, tmpTargetPointID As Integer
	Dim w As Integer, h As Integer
	Dim i As Integer
	
	w = GetWidthSpace(Universe.Map)
	h = GetHeightSpace(Universe.Map)
	
	// 最も近い目的地を検索
        targetPointID=-1
	minDistance = Sqr(w^2 + h^2)
	For i=0 To CountToken(toPointIDArray) - 1
		tmpTargetPointID = CInt(GetToken(toPointIDArray, i))
		tmpDistance = @a_star_distance_id(fromPointID, tmpTargetPointID)
		If (tmpDistance <= minDistance) And (tmpDistance) > 0 Then
			minDistance = tmpDistance
			targetPointID = tmpTargetPointID
		End If
	Next i
	
        If targetPointID==-1 Then
             Return("")
        Else
	     Return(a_star_id(fromPointID, targetPointID))
        End If
}

// A*探索アルゴリズムで求められるPoint間の距離（PointIDで検索）
Function a_star_distance_id(fromPointID As Integer, toPointID As Integer) As Double
{
	Dim fromPointAgt As Agt, toPointAgt As Agt
	
	fromPointAgt = Universe.Map.Point(fromPointID)
	toPointAgt = Universe.Map.Point(toPointID)

	Return(a_star_distance(fromPointAgt, toPointAgt))
}

// 2つのPoint間のリンクを切断（PointIDで検索）
Sub cut_link_id(fromPointID As Integer, toPointID As Integer)
{
	Dim fromPointAgt As Agt, toPointAgt As Agt
	
	fromPointAgt = Universe.Map.Point(fromPointID)
	toPointAgt = Universe.Map.Point(toPointID)
	
	cut_link(fromPointAgt, toPointAgt)
}

// 2つのPoint間のリンクを確認（PointIDで検索）
// 　返り値：True 接続している 、False 接続していない
Function check_link_id(fromPointID As Integer, toPointID As Integer) As Boolean
{
	Dim fromPointAgt As Agt, toPointAgt As Agt
	
	fromPointAgt = Universe.Map.Point(fromPointID)
	toPointAgt = Universe.Map.Point(toPointID)
	
	Return(check_link(fromPointAgt, toPointAgt))
}

// 2つのPoint間のリンクを取得（PointIDで検索）
// 　返り値：リンクID（接続していない場合は-1）
Function get_link_id(fromPointID As Integer, toPointID As Integer) As Integer
{
	Dim fromPointAgt As Agt, toPointAgt As Agt
	
	fromPointAgt = Universe.Map.Point(fromPointID)
	toPointAgt = Universe.Map.Point(toPointID)
	
	Return(get_link(fromPointAgt, toPointAgt))
}

Function a_star_with_cost(fromPointAgt As Agt, toPointAgt As Agt) As String
{
	Dim pointAgtSet As AgtSet, pointAgt As Agt
	Dim openPointAgtSet As AgtSet, closePointAgtSet As AgtSet
	Dim targetPointAgt As Agt, nearPointAgt As Agt
	Dim f_dash As Double
	Dim oneParentPointAgt As Agt
	Dim rtnValue As String
	
	rtnValue = ""
	
	If CInt(fromPointAgt) == CInt(toPointAgt) Then
		// 同一Pointのときは""を返す
	Else
		// 変数の初期化
		MakeAgtSet(pointAgtSet, Universe.Map.Point)
		For Each pointAgt In pointAgtSet
			pointAgt.g = 0
			pointAgt.f = 0
			pointAgt.ParentPointAgt = pointAgt
		Next pointAgt

		// スタートノードをOpenリストに追加
		AddAgt(openPointAgtSet, fromPointAgt)
		fromPointAgt.ParentPointAgt = fromPointAgt
		fromPointAgt.g = 0
		fromPointAgt.f = get_cost(fromPointAgt, toPointAgt)

		Do While(1)
			// エラーチェック
			If CountAgtSet(openPointAgtSet) == 0 Then
				Break
			End If
			
			// Openリストで最小コストを持つtargetPointAgtを取得
			SortAgtSet(openPointAgtSet, "f", True)
			targetPointAgt = GetAgt(openPointAgtSet, 0)
			DelAgtSet2(openPointAgtSet, targetPointAgt)
			AddAgt(closePointAgtSet, targetPointAgt)
					
			If CInt(targetPointAgt) == CInt(toPointAgt) Then
				// ゴールの場合
				Break
			End If

			// 隣接しているPointに対して処理
			For Each nearPointAgt In targetPointAgt.NearAgtSet
				// f_dashの計算
				nearPointAgt.g = targetPointAgt.g + get_cost(targetPointAgt, nearPointAgt)
				f_dash = nearPointAgt.g + get_cost(nearPointAgt, toPointAgt)
				 
				If (GetAgtEntry(openPointAgtSet, nearPointAgt) == -1) And (GetAgtEntry(closePointAgtSet, nearPointAgt) == -1) Then
					// 対応1：新規Pointの場合
					nearPointAgt.f = f_dash
					nearPointAgt.ParentPointAgt = targetPointAgt
					AddAgt(openPointAgtSet, nearPointAgt)
				ElseIf GetAgtEntry(openPointAgtSet, nearPointAgt) > -1 Then
					If f_dash < nearPointAgt.f Then		
						// 対応2：新規Pointの場合
						nearPointAgt.f = f_dash
						nearPointAgt.ParentPointAgt = targetPointAgt
					End If
				ElseIf GetAgtEntry(closePointAgtSet, nearPointAgt) > -1 Then
					If f_dash < nearPointAgt.f Then		
						// 対応3
						nearPointAgt.f = f_dash
						DelAgtSet2(closePointAgtSet, nearPointAgt)
						AddAgt(openPointAgtSet, nearPointAgt)
						nearPointAgt.ParentPointAgt = targetPointAgt
					End If
				End If
			Next pointAgt
		Loop

		// 経路の生成
		Do While(1)
			If CInt(targetPointAgt) == CInt(fromPointAgt) Then
				Break
			ElseIf Len(rtnValue) == 0 Then
				rtnValue = CStr(targetPointAgt.ID)
			Else
				oneParentPointAgt = targetPointAgt.ParentPointAgt
				rtnValue = CStr(oneParentPointAgt.ID) & "," & rtnValue
				targetPointAgt = targetPointAgt.ParentPointAgt
			End If
		Loop
	End If
	
	// 目的地に到達できない場合はクリア
	If CInt(GetToken(rtnValue, CountToken(rtnValue) - 1)) <> toPointAgt.ID Then
		rtnValue = ""
	End If
	
	Return(rtnValue)
}

// 2つのPoint間のCost取得
Function get_cost(fromPointAgt As Agt, toPointAgt As Agt) As Double
{
	Dim one As Agt
	Dim links As Agtset
	If check_link_id(fromPointAgt.ID, toPointAgt.ID)==True Then
		MakeAgtSet(links, Universe.Link)
		one=GetAgt(links,get_link_id(fromPointAgt.ID, toPointAgt.ID))
		//Return(MeasureDistance(fromPointAgt.X, fromPointAgt.Y, toPointAgt.X, toPointAgt.Y, Universe.Map)/one.avg_speed/Universe.step_per_second)
		If fromPointAgt.ID < toPointAgt.ID Then
                    Return(one.cost(0))
                Else
                    Return(one.cost(1))
                End If
	Else
		Return(MeasureDistance(fromPointAgt.X, fromPointAgt.Y, toPointAgt.X, toPointAgt.Y, Universe.Map)/10.0)
	End If
}


// A*探索アルゴリズムの計算（PointIDで検索、複数の目的地のうち最も近い目的地の経路を探索）
Function a_star_with_cost_id_array(fromPointID As Integer, toPointIDArray As String) As String
{
	Dim targetPointID As Integer, minCost As Double, tmpCost As Double, tmpTargetPointID As Integer
	Dim w As Integer, h As Integer
	Dim i As Integer
	
	w = GetWidthSpace(Universe.Map)
	h = GetHeightSpace(Universe.Map)
	
	// 最も近い目的地を検索
        targetPointID=-1
	minCost = Sqr(w^2 + h^2)/60*Universe.scale
	For i=0 To CountToken(toPointIDArray) - 1
		tmpTargetPointID = CInt(GetToken(toPointIDArray, i))
		tmpCost = @a_star_cost_id(fromPointID, tmpTargetPointID)
		If (tmpCost <= minCost) And (tmpCost) > 0 Then
			minCost = tmpCost
			targetPointID = tmpTargetPointID
		End If
	Next i
	
        If targetPointID==-1 Then
             Return("")
        Else
	     Return(a_star_with_cost_id(fromPointID, targetPointID))
        End If
}

// A*探索アルゴリズムで求められるPoint間の距離（PointIDで検索）
Function a_star_cost_id(fromPointID As Integer, toPointID As Integer) As Double
{
	Dim fromPointAgt As Agt, toPointAgt As Agt
	
	fromPointAgt = Universe.Map.Point(fromPointID)
	toPointAgt = Universe.Map.Point(toPointID)

	Return(a_star_cost(fromPointAgt, toPointAgt))
}

// A*探索アルゴリズムの計算（PointIDで検索）
Function a_star_with_cost_id(fromPointID As Integer, toPointID As Integer) As String
{
	Dim fromPointAgt As Agt, toPointAgt As Agt
	
	fromPointAgt = Universe.Map.Point(fromPointID)
	toPointAgt = Universe.Map.Point(toPointID)

	Return(a_star_with_cost(fromPointAgt, toPointAgt))
}

// A*探索アルゴリズムで求められるPoint間の距離
Function a_star_cost(fromPointAgt As Agt, toPointAgt As Agt) As Double
{
	Dim oneRouteArray As String 
	Dim beginPointAgt As Agt, endPointAgt As Agt
	Dim d As Double
	Dim i As Integer
	Dim rtnValue As Double
	Dim one As Agt
	Dim links As Agtset
	MakeAgtSet(links, Universe.Link)

	rtnValue = 0.0
	
	oneRouteArray = a_star_with_cost(fromPointAgt, toPointAgt)

	If CountToken(oneRouteArray) >= 2 Then
		For i=0 To CountToken(oneRouteArray) -2
			beginPointAgt = Universe.Map.Point(CInt(GetToken(oneRouteArray, i)))
			endPointAgt = Universe.Map.Point(CInt(GetToken(oneRouteArray, i + 1)))
		
			If 	beginPointAgt.ID <> endPointAgt.ID Then
				// 同一Pointではない場合
				one=GetAgt(links,get_link_id(beginPointAgt.ID, endPointAgt.ID))
				//rtnValue = rtnValue + Sqr((endPointAgt.X - beginPointAgt.X)^2 + (endPointAgt.Y - beginPointAgt.Y)^2)/one.avg_speed
				If beginPointAgt.ID < endPointAgt.ID Then
                                    rtnValue = rtnValue + one.cost(0)
                                Else
                                    rtnValue = rtnValue + one.cost(1)
                                End If
			End If
		Next i
	End If

	Return(rtnValue)
}